#include "GraphicsContext.h"
#include "Renderer.h"
#include "Papyrus/Debug/Log.h"

#ifdef PPR_PLATFORM_WINDOWS
    #include "Papyrus/Platform/Windows/OpenGLContext.h"
#elif defined(PPR_PLATFORM_LINUX)
    #include "Papyrus/Platform/Linux/OpenGLContext.h"
#endif

namespace Papyrus
{
    std::unique_ptr<GraphicsContext> GraphicsContext::create(void* windowHandle)
    {
        switch (Renderer::getAPI())
        {
            case RendererAPI::OpenGL:
#ifdef PPR_PLATFORM_WINDOWS
                return std::make_unique<OpenGLContext>(static_cast<HWND>(windowHandle));
#elif defined(PPR_PLATFORM_LINUX)
        //todo: implement opengl context for linux
#endif
            case RendererAPI::Vulkan:
                PPR_CORE_ASSERT(false, "Vulkan API has not been implemented in the engine yet!");

            case RendererAPI::DirectX12:
                PPR_CORE_ASSERT(false, "DirecX12 API has not been implemented in the engine yet!.");
                return nullptr;

            case RendererAPI::None:
            default:
                PPR_CORE_ASSERT(false, "None is not a valid renderer.");
                return nullptr;

        }
    }
}