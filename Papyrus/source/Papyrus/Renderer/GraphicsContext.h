#ifndef PAPYRUSENGINE_GRAPHICSCONTEXT_H
#define PAPYRUSENGINE_GRAPHICSCONTEXT_H
#include <memory>

#include "Papyrus/Core/Core.h"

namespace Papyrus
{
    class GraphicsContext
    {
    public:
        virtual ~GraphicsContext() = default;

        virtual void init() = 0;
        virtual void swapBuffers() = 0;

        static std::unique_ptr<GraphicsContext> create(void* windowHandle);
    };
}




#endif //PAPYRUSENGINE_GRAPHICSCONTEXT_H
