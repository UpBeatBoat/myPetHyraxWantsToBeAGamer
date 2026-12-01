#include "stdafx.h"
#include "MyGame.h"

CMyGame game;
CGameApp app;

int main(int argc, char* argv[])
{
	//app.DebugMemoryLeaks();
	app.OpenWindow(1280, 768, "Pathfinder");
	//app.OpenFullScreen(1280, 768, 24);
	//app.OpenConsole();
	app.SetClearColor(CColor(242,206,162,255));
	app.Run(&game);
	return(0);
}
