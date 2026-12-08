#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace projectv::core
{
    enum class TextureType
    {
        Texture2D = 0,

        CubeMap,

        MAX
    };

    /**
     * @brief Supported texture formats.
     */
    enum class TextureFormat
    {
        /**
         * @brief Invalid or unspecified texture format.
         */
        Unknown = 0,

        /**
         * @brief 8-bit unsigned normalized RGBA format.
         */
        R8G8B8A8_UNorm,

        /**
         * @brief 16-bit floating-point RGBA format.
         */
        R16G16B16A16_Float,

        /**
         * @brief 32-bit floating-point RGBA format.
         */
        R32G32B32A32_Float,

        /**
         * @brief 24-bit depth and 8-bit stencil format.
         */
        D24S8,

        /**
         * @brief 8-bit RGBA whose colour channels are sRGB encoded (alpha is
         *        linear). Sampling returns linear values.
         */
        R8G8B8A8_SRGB,

        /**
         * @brief Packed unsigned float RGB, 4 bytes per pixel: 9-bit
         *        mantissas that share a 5-bit exponent. No alpha.
         */
        E5B9G9R9_UFloat,

        /**
         * @brief ASTC block compression, 4x4 texels per 16-byte block, linear.
         */
        ASTC_4x4_UNorm,

        /**
         * @brief ASTC block compression, 4x4 texels per 16-byte block, sRGB
         *        colour (alpha is linear).
         */
        ASTC_4x4_SRGB,

        /**
         * @brief Sentinel value representing the number of texture formats.
         */
        MAX
    };

    /**
     * @brief Intended usage of a texture resource.
     */
    enum class TextureUsage : std::uint32_t
    {
        /**
         * @brief No usage flags specified.
         */
        None = 0,

        /**
         * @brief Texture can be sampled by shaders.
         */
        Sampled = 1 << 0,

        /**
         * @brief Texture can be used as a render target.
         */
        RenderTarget = 1 << 1,

        /**
         * @brief Texture can be used as a depth-stencil target.
         */
        DepthStencil = 1 << 2
    };

    /**
     * @brief Unique identifier for a texture resource.
     */
    using TextureId = std::uint32_t;

    /**
     * @brief Describes a texture resource.
     */
    struct TextureDesc
    {
        /**
         * @brief Width in pixels of mip level 0.
         */
        std::uint32_t width = 0;

        /**
         * @brief Height in pixels of mip level 0.
         */
        std::uint32_t height = 0;

        /**
         * @brief Number of mip levels, including the full-size level 0.
         */
        std::uint32_t mipLevels = 1;

        /**
         * @brief Number of layers: 6 for a cubemap (faces +X, -X, +Y, -Y,
         *        +Z, -Z in that order), otherwise 1.
         */
        std::uint32_t layers = 1;

        /**
         * @brief Texture pixel format.
         */
        TextureFormat format = TextureFormat::Unknown;

        /**
         * @brief Intended usage of the texture.
         */
        TextureUsage usage = TextureUsage::Sampled;

        TextureType type = TextureType::Texture2D;

        /**
         * @brief Byte offset in Texture::data where each mip level starts.
         *
         * One entry per mip level; index 0 is the full-size level. Levels do
         * not have to be stored in order (KTX2 files store the smallest
         * first). The layers of a level are stored one after another, so use
         * offset() to find a single layer.
         */
        std::vector<std::size_t> mipLevelOffsets;

        /**
         * @brief Size in bytes of one layer (one cubemap face) at each mip
         *        level.
         *
         * One entry per mip level. All layers of a level have the same size,
         * so the whole level is layers * layerSizes[level] bytes.
         */
        std::vector<std::size_t> layerSizes;

        /**
         * @brief Creates a description with one mipLevelOffsets and one
         *        layerSizes entry per mip level, all set to 0.
         */
        TextureDesc(std::uint32_t inMipLevels = 1, std::uint32_t inLayers = 1)
            : mipLevels(inMipLevels), layers(inLayers),
              mipLevelOffsets(inMipLevels, 0), layerSizes(inMipLevels, 0)
        {
        }

        /**
         * @brief Byte offset in Texture::data of one layer of one mip level.
         *
         * @param mipLevel Mip level, less than mipLevels.
         * @param layer    Layer (cubemap face), less than layers.
         */
        [[nodiscard]] std::size_t offset(std::uint32_t mipLevel, std::uint32_t layer = 0) const
        {
            return mipLevelOffsets[mipLevel] + layer * layerSizes[mipLevel];
        }
    };

    /**
     * @brief Represents a texture resource.
     */
    struct Texture
    {
        /**
         * @brief Unique identifier of the texture.
         */
        TextureId id = 0;

        /**
         * @brief Texture description.
         */
        TextureDesc desc{};

        /**
         * @brief Image data of every mip level and layer.
         *
         * desc.offset(level, layer) gives where an image starts and
         * desc.layerSizes[level] how many bytes it has. Within an image, rows
         * are tightly packed (no padding) and laid out top to bottom, unless
         * the texture was flipped vertically while loading. Uncompressed
         * formats store pixels in desc.format; block-compressed formats
         * (ASTC) store blocks row by row. Floating-point channels are stored
         * in the platform's native byte order.
         */
        std::vector<std::uint8_t> data;
    };
}