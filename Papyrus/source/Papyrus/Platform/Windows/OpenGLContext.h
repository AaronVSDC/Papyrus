//
// Created by quint on 9/14/2026.
//

#ifndef PAPYRUSENGINE_OPENGLCONTEXT_H
#define PAPYRUSENGINE_OPENGLCONTEXT_H
#include "Papyrus/Renderer/GraphicsContext.h"

namespace Papyrus
{
    class OpenGLContext : public GraphicsContext
    {
    public:
        explicit OpenGLContext(HWND windowHandle);
        ~OpenGLContext() override;

        void init() override;
        void swapBuffers() override;

    private:
        HWND m_WindowHandle;
        HDC m_DeviceContext = nullptr;
        HGLRC m_RenderContext = nullptr;

    };
}
#endif //PAPYRUSENGINE_OPENGLCONTEXT_H
