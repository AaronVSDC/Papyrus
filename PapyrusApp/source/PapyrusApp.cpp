#include <Papyrus.h>



class PapyrusApp final : public Papyrus::Application
{
public:
	PapyrusApp(int argc, char** argv) : Papyrus::Application(argc, argv) {}
	~PapyrusApp() override = default;

};

Papyrus::Application* Papyrus::createApplication(int arc, char** arv)
{
	return new PapyrusApp(arc, arv);
}
