#ifndef PAPYRUSENGINE_RENDERER_H
#define PAPYRUSENGINE_RENDERER_H
#include "Papyrus/Core/Core.h"

namespace Papyrus
{
    enum class RendererAPI : uint8_t
    {
        None = 0,
        OpenGL,
        Vulkan,
        DirectX12
    };


    class PAPYRUS_API Renderer final
    {
    public:
        Renderer() = delete;
        Renderer(const Renderer&) = delete;
        Renderer(Renderer&&) = delete;
        Renderer& operator=(const Renderer&) = delete;
        Renderer& operator=(Renderer&&) = delete;

        static RendererAPI getAPI() noexcept {return s_API; }
        static void setAPI(const RendererAPI api) noexcept { s_API = api;}

        static RendererAPI parseAPIFromArgs(int argc, char** argv);
    private:
        static inline RendererAPI s_API = RendererAPI::None;
    };

}

#endif //PAPYRUSENGINE_RENDERERAPI_H
