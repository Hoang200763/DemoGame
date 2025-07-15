#include "../build/build_files/Game.h"
#include <raylib.h>

int main ()
{
	Game game;
	
	// game loop
	while (!WindowShouldClose())
	{
		game.Update();
		game.Draw();
	}

	game.Shutdown();

	return 0;
}
