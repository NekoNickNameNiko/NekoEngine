#include <NekoEngine.h>
#include <application.h>

using namespace std;

int main(int argc, char* argv[])
{
    Application* app = new Application();

    try
    {
        app->Run();
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    delete app;
    return EXIT_SUCCESS;
}
