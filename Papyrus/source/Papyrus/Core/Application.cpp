#include "Application.h"
#include "../Debug/Log.h"
#include "Papyrus/Core/Time.h"
#include "Papyrus/Event/EventSystem.h"
namespace Papyrus 
{
	Application::Application(int argc, char** argv)
	{
		PPR_LOG_INIT;
		RendererAPI api = Renderer::parseAPIFromArgs(argc, argv);
		Renderer::setAPI(api);
		m_Window = std::unique_ptr<Window>(Window::create());
	}

	Application::~Application()
	{
	}
	void Application::run()
	{

		auto lastTime = std::chrono::high_resolution_clock::now(); 
		while (m_Running)
		{
			const auto currentTime = std::chrono::high_resolution_clock::now(); 
			const double deltaTime = std::chrono::duration<double>(currentTime - lastTime).count(); 
			lastTime = currentTime; 

			Time::update(deltaTime); 
			m_Window->update();

			EventSystem::dispatchQueuedEvents(Time::totalTime());

		}
	}
}