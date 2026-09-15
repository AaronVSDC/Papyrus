#include "OpenGLContext.h"
#include "../../Debug/Log.h"

#include <glad/gl.h>
#include <glad/wgl.h>


namespace Papyrus
{
	OpenGLContext::OpenGLContext(HWND windowHandle)
		:m_WindowHandle(windowHandle)
    {
		PPR_CORE_ASSERT(windowHandle, "OpenGL created with a null window handle.");
    }

    OpenGLContext::~OpenGLContext()
	{
		if (m_RenderContext)
		{
			wglMakeCurrent(nullptr, nullptr);
			wglDeleteContext(m_RenderContext);
			m_RenderContext = nullptr;
		}
		if (m_DeviceContext)
		{
			ReleaseDC(m_WindowHandle, m_DeviceContext);
			m_DeviceContext = nullptr;
		}
	}

    void OpenGLContext::init()
    {
	    m_DeviceContext = GetDC(m_WindowHandle);
		PPR_CORE_ASSERT(m_DeviceContext, "Could not get device context (HDC).");

		PIXELFORMATDESCRIPTOR pfd = {};
		pfd.nSize = sizeof(pfd);
		pfd.nVersion = 1;
		pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
		pfd.iPixelType = PFD_TYPE_RGBA;
		pfd.cColorBits = 32;
		pfd.cDepthBits = 24;
		pfd.cStencilBits = 8;
		pfd.iLayerType = PFD_MAIN_PLANE;

		int pixelFormat = ChoosePixelFormat(m_DeviceContext, &pfd);
		PPR_CORE_ASSERT(pixelFormat != 0, "Could not find a suitable PixelFormat.");
		PPR_CORE_ASSERT(SetPixelFormat(m_DeviceContext, pixelFormat, &pfd), "Could not set PixelFormat.");

		HGLRC dummyContext = wglCreateContext(m_DeviceContext); //dummy context because wglGetProcAddress requires a context to exist first before it will return a valid result. a little annoying. legacy reasons.
		wglMakeCurrent(m_DeviceContext, dummyContext);

		int wglVersion = gladLoaderLoadWGL(m_DeviceContext);
		PPR_CORE_ASSERT(wglVersion != 0, "Failed to load WGL extension via glad.");
		PPR_CORE_ASSERT(GLAD_WGL_ARB_create_context, "GLAD_WGL_ARB_create_context not supported.");

		int attribs[] = {
			WGL_CONTEXT_MAJOR_VERSION_ARB,      4,
			WGL_CONTEXT_MINOR_VERSION_ARB,      6,
			WGL_CONTEXT_PROFILE_MASK_ARB,     WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
			0
		};

		m_RenderContext = wglCreateContextAttribsARB(m_DeviceContext, nullptr, attribs);
		PPR_CORE_ASSERT(m_RenderContext, "Could not create OpenGL 4.6 core context.");

		wglMakeCurrent(nullptr, nullptr);
		wglDeleteContext(dummyContext); //goodbye annoying legacy context.
		PPR_CORE_ASSERT(wglMakeCurrent(m_DeviceContext, m_RenderContext), "Could not activate the real context.");

		int glVersion = gladLoaderLoadGL();
		PPR_CORE_ASSERT(glVersion != 0, "Failed to initialize GLAD (GL).");

		PPR_CORE_INFO("OpenGL Info:");
		PPR_CORE_INFO("  Vendor:   {0}", reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
		PPR_CORE_INFO("  Renderer: {0}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
		PPR_CORE_INFO("  Version:  {0}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    }

	void OpenGLContext::swapBuffers()
	{
		PPR_CORE_ASSERT(m_DeviceContext, "Cannot swap buffers: HDC is null.");
		SwapBuffers(m_DeviceContext);
	}
}
