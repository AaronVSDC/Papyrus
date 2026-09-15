# DOWNLOAD DEPENDENCIES
# -----------------------------------------------------------------
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

vendor_add(spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG v1.17.0
)

# -----------------------------------------------------------------
# GLAD
# -----------------------------------------------------------------

add_library(glad STATIC
        vendor/glad2/src/gl.c
        vendor/glad2/src/wgl.c
)

target_include_directories(glad
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad2/include
)

# -----------------------------------------------------------------
# PAPYRUS
# -----------------------------------------------------------------

add_library(Papyrus SHARED
        source/Papyrus.h
        source/Papyrus/Debug/Log.cpp
        source/Papyrus/Core/Application.cpp
        source/Papyrus/Core/Core.h
        source/Papyrus/Core/EntryPoint.h
        source/Papyrus/Core/KeyCodes.h
        source/Papyrus/Event/Event.cpp
        source/Papyrus/Event/EventSystem.cpp
        source/Papyrus/Event/EventListener.cpp
        source/Papyrus/Core/Time.cpp
        source/Papyrus/Core/Window.cpp
        source/Papyrus/Debug/DebugName.h
        source/Papyrus/Event/EventPool.h
        source/Papyrus/Renderer/Renderer.h
        source/Papyrus/Renderer/GraphicsContext.h
        source/Papyrus/Renderer/GraphicsContext.cpp
        source/Papyrus/Renderer/Renderer.cpp
)

# Platform-specific sources
if(WIN32)
    target_sources(Papyrus PRIVATE
            source/Papyrus/Platform/Windows/WindowsWindow.cpp
            source/Papyrus/Platform/Windows/OpenGLContext.cpp
    )
elseif(UNIX)
    target_sources(Papyrus PRIVATE
            source/Papyrus/Platform/Linux/LinuxWindow.cpp
            source/Papyrus/Platform/Linux/OpenGLContext.cpp
    )
endif()

target_include_directories(Papyrus
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/source
)

target_link_libraries(Papyrus
        PUBLIC
        spdlog::spdlog
        glad
)

if(WIN32)
    target_link_libraries(Papyrus PUBLIC opengl32)
elseif(UNIX)
    target_link_libraries(Papyrus PUBLIC GL)
endif()

target_precompile_headers(Papyrus PRIVATE ppch.h)

target_compile_definitions(Papyrus PRIVATE PPR_BUILD_DLL)

if(UNIX)
    set_target_properties(Papyrus PROPERTIES
            CXX_VISIBILITY_PRESET hidden
            VISIBILITY_INLINES_HIDDEN ON
    )
endif()