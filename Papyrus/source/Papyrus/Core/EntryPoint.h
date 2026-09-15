#ifndef PAPYRUSENGINE_ENTRY_POINT_H
#define PAPYRUSENGINE_ENTRY_POINT_H


extern Papyrus::Application* Papyrus::createApplication(int argc, char** argv);

#ifdef PPR_PLATFORM_WINDOWS

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow)
{
	HANDLE mutex = CreateMutexW(nullptr, FALSE, L"PapyrusEngine_SingleInstanceMutex");
	if (GetLastError() == ERROR_ALREADY_EXISTS)
	{
		MessageBoxW(nullptr, L"Application is already running.", L"Papyrus Engine", MB_ICONWARNING);
		return 0;
	}

#ifdef PPR_DEBUG
	AllocConsole();
#endif


	//todo: pass in the argc and argv and choose api that way. right now it defaults to openGL
	auto app = Papyrus::createApplication(0, nullptr);
	app->run();
	delete app;
	return 0;
}


#elif defined(PPR_PLATFORM_LINUX)
int main(int, char**) 
{
	auto app = Papyrus::createApplication();
	app->run();
	delete app;
}
#endif
#endif