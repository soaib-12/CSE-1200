	#include "iGraphics.h"
	#include <math.h>
	#include<windows.h>
	#include<mmsystem.h>
	#pragma comment(lib,"winmm.lib")
	#include "Variables.h"
	#include "Character.h"
	#include "Zombies.h"
	#include "Bullet.h"
	#include"Utils.h"

	void iMouseMove(int mx, int my) 
	{
		// Triggered when the mouse is moved with a button pressed/while clicked
	}

	void iPassiveMouseMove(int mx, int my) 
	{
		p_mouseX = mx;
		p_mouseY = my;

		if (gameState == 0) 
		{
			hoveredButton = -1; // Reset

			if (mx >= 300 && mx <= 450 && my >= 230 && my <= 265) 
			{
				hoveredButton = 0; // Start Game
			}
			else if (mx >= 320 && mx <= 430 && my >= 170 && my <= 210) 
			{
				hoveredButton = 1; // Options
			}
			else if (mx >= 325 && mx <= 425 && my >= 120 && my <= 150) 
			{
				hoveredButton = 2; // Credits
			}
			else if (mx >= 310 && mx <= 440 && my >= 65 && my <= 110) 
			{
				hoveredButton = 3; // Exit
			}
		}
	}

	void iMouse(int button, int state, int mx, int my) 
	{
		if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) 
		{
		
				characterSelection(mx,my);

				if (gameState == 1 || gameState == 3 || gameState == 4 && mx >= 20 && mx <= 20 + 35 && my >= 700 && my <= 700 + 35)
				{
					gameState = 0;
				}
				if (gameState == 0 && mx >= 300 && mx <= 450 && my >= 230 && my <= 265) 
				{
					
					gameState = 1;
				}
				if (gameState == 0 && mx >= 320 && mx <= 430 && my >= 170 && my <= 210) 
				{
					gameState = 3; //options
				}
				if (gameState == 0 && mx >= 325 && mx <= 425 && my >= 120 && my <= 150) 
				{
					gameState = 4; //credits
				}
				if (gameState == 0 && mx >= 310 && mx <= 440 && my >= 65 && my <= 110) 
				{
					exit(0);
				}



				// Shooting mechanism
				if (gameState == 2) 
				{
				
					if (!isPaused && mx >= 20 && mx <= 20 + 35 && my >= 700 && my <= 700 + 35)
					{
						isPaused = true;
					
					}
					if (isPaused && mx >= 262 - 12 && mx <= 481 + 12 && my >= 400 - 12 && my <= 435 + 12)
					{

						isPaused = false; 

					}

					if (isPaused && mx >= 274 && mx <= 476 && my >= 297 && my <= 334)
					{
						gameState = 3;
						isPaused = true;
					}

					if (isPaused && mx >= 299 && mx <= 471 && my >= 265 && my <= 303)
					{
						exit(0);
						isPaused = false;
					}
					if (isPaused && mx >= 288 && mx <= 459 && my >= 196 && my <= 240)
					{
						gameState = 0;
						isPaused = false;
					}
					if (!isPaused && bulletCount < 100) 
					{

						bulletGo(mx, my);

					}
					if (levelCleared && mx >= 220 && mx <= 515 && my >= 133 && my <= 180){
						gameState = 0;
					}
				}
			}
			if (gameState == 5)
			{
				if (mx >= 221 && mx <= 517 && my >= 231 && my <= 261){
					resetGame();
					gameState = 0;

				}
	
		}
			if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) 
			{
				
			}
	}

	
	void fixedUpdate() {
		int playerMapX = -map_x + m_centerX;
		int playerMapY = -map_y + m_centerY;
		
		if (deadZombies() && playerMapX >= 900 && playerMapX <= 950 &&
			playerMapY >= 850 && playerMapY <= 910 ) {
			levelCleared = true;
		
		}
		if ((isKeyPressed('a') || isSpecialKeyPressed(GLUT_KEY_LEFT)) && map_x < 350) 
		{
			if (canMove(playerMapX - PlayerSpeed, playerMapY))
				map_x += PlayerSpeed;
		}
		if ((isKeyPressed('s') || isSpecialKeyPressed(GLUT_KEY_DOWN)) && map_y < 350) 
		{
			if (canMove(playerMapX, playerMapY - PlayerSpeed)) 
			{
				map_y += PlayerSpeed;
			}
		}
		if ((isKeyPressed('w') || isSpecialKeyPressed(GLUT_KEY_UP)) && map_y > -600) 
		{
			if (canMove(playerMapX, playerMapY + PlayerSpeed)) 
			{
				map_y -= PlayerSpeed;
			}
		}
		if ((isKeyPressed('d') || isSpecialKeyPressed(GLUT_KEY_RIGHT)) && map_x > -600) 
		{
			if (canMove(playerMapX + PlayerSpeed, playerMapY)) 
			{
				map_x -= PlayerSpeed;
			}
		}

		if (deadZombies() && playerMapX >=900 && playerMapX <= 950 && playerMapY >= 850 && playerMapY <= 910) {
		
			levelCleared = true;
		}

		characterInCenter(player_x, player_y);
		updateZombies();
		checkBulletZombieCollision();
		updateBullet();

		if (isKeyPressed(' ')) 
		{
			// Playing the audio once
			mciSendString("play ggsong from 0", NULL, 0, NULL);
		}
	}

	void iDraw() 
	{
		iClear();
		hoverButton();
		if (gameState == 1) 
		{
			iShowImage(0, 0, s_width, s_height, charselection);
		}
		else if (gameState == 2) 
		{

			iShowImage(map_x, map_y, 1000, 1000, mapImage);
			iShowImage(20, 700, 35, 35, pauseButtonImage);
			iShowImage(530, 700, 210, 30, healthBar[currentHealthIndex]);
			if (isPaused)
			{

				iFilledRectangle(0, 0, s_width, s_height);
				iShowImage(0, 0, 750, 750, pauseMenuImage);
				return;
			}

		
			characterInCenter(player_x, player_y);
			rotation();

			zombieShow();

			drawBullets();

			if (levelCleared) {
				iClear();
				iShowImage(0, 0, s_width, s_height, levelClearedImage);
				return;
			}
		}
		else if (gameState == 3) 
		{
			iShowImage(0, 0, s_width, s_height, options); //options
		}
		else if (gameState == 4) 
		{
			iShowImage(0, 0, s_width, s_height, credits); //credits
		}
		else if (gameState == 5)
		{
			iShowImage(0, 0, s_width, s_height, gameOverImage);
		}
	}

	int main() 
	{

		iInitialize(s_width, s_height, "Project Silent Dawn");

		menu = iLoadImage("assets/mainmenu.jpg");
		charselection = iLoadImage("assets/charselection.jpg");
		mapImage = iLoadImage("assets/mapImage.jpg");
		options = iLoadImage("assets/options.jpg");
		credits = iLoadImage("assets/credits.jpg");
		pauseButtonImage = iLoadImage("assets/pauseButton.png");
		pauseMenuImage = iLoadImage("assets/pausemenu.png");
		gameOverImage = iLoadImage("assets/gameOver.jpg");
		levelClearedImage = iLoadImage("assets/levelCleared.jpg");
		startImage = iLoadImage("assets/startImage.jpg");
		optionImage = iLoadImage("assets/Options2.jpg");
		creditImage = iLoadImage("assets/credits2.jpg");
		exitImage = iLoadImage("assets/exitGame.jpg");

		Audio_OpenAll();
		PlayIntroMusic();

		loadHealthBar();
		heroLoad();
		level1walls();
		loadZombie();
		zombieSpawn();
		patrolRoute();
		updateZombies();
		loadBullets();
		iSetTimer(100, updateAttackFrame); 

		iStart();
		return 0;
	}