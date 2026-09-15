#include "Renderer.h"
#include "Papyrus/Debug/Log.h"

namespace Papyrus
{
    RendererAPI Renderer::parseAPIFromArgs(int argc, char **argv)
    {
        if (argc <= 0 || argv == nullptr)
            return RendererAPI::OpenGL;

        for (int i = 0; i < argc; ++i)
        {
            if (std::strncmp(argv[i], "-api=", 5) == 0)
            {
                const char* value = argv[i] + 5;
                if (std::strcmp(value, "opengl") == 0)    return RendererAPI::OpenGL;
                if (std::strcmp(value, "vulkan") == 0)    return RendererAPI::Vulkan;
                if (std::strcmp(value, "directx12") == 0) return RendererAPI::DirectX12;

                PPR_CORE_CRITICAL("Unknown -api= value: {0}", value);
            }
        }
        return RendererAPI::None;
    }
}
