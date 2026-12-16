#include <raylib.h>
#include "gameMain.h"


#include <iostream>




struct gameData 
{
    float positionX = 100; // initialize your variables always
    float positionY = 100;

}gameData;

bool initGame()
{

    


    return true;
}

bool updateGame()
{

    

		
		

    
    int WindowHeight = GetScreenHeight(); 
    int WindowWidth = GetScreenWidth();
    
    
    
    

	DrawFPS(10, 40);
    DrawText("Press w,a,s,d to move", 0, WindowHeight - 40, 20, PINK);
    DrawText("Press ESC to exit the game", 0, WindowHeight - 20, 20, PINK);

    

    

    float deltaTime = GetFrameTime();
    if (deltaTime > 1.f / 5) {deltaTime = 1 / 5.f;}

     // deltaTime here lets us move the player 
   // if (IsKeyDown(KEY_S)) {gameData.positionY += 200 * deltaTime;} // the same amount, no matter how many FPS
   // if (IsKeyDown(KEY_A)) {gameData.positionX -= 200 * deltaTime;} // because instead of moving it for example at
    //if (IsKeyDown(KEY_D)) {gameData.positionX += 200 * deltaTime;} // 240fps * 200 pixels per second
//                                                                 //we now use deltaTime which measure time elapsed since last frame
//                                                                 // meaning more FPS move for less time, lowe FPS move for longer time.
    
    
    


        


    return true;
}

void closeGame()
{

}