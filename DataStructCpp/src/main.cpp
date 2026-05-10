#include "core/Application.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow)
{
    Application app;

    if (!app.Init(hInstance, nCmdShow))
        return -1;

    app.Run();
    app.Shutdown();

    return 0;
}