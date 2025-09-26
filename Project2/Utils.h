	#ifndef UTILS_H
	#define UTILS_H
	#include "Character.h"
	int s_height = 750;		//screen height
	int s_width = 750;		//screen width
	int m_centerX = (s_width / 2) - (p_width / 2);		//setting the rect 
	int m_centerY = (s_height / 2) - (p_height / 2);	//	"	"
	int mapImage;
	//Audio Function

	void Audio_OpenAll(){
		mciSendString("open \"assets//game.mp3\" alias game", NULL, 0, NULL);
		mciSendString("open \"assets//intro.mp3\" alias intro", NULL, 0, NULL);
		mciSendString("open \"assets//bullet.mp3\" alias bullet", NULL, 0, NULL);
	}

	void Audio_CloseAll(){
		mciSendString("close game", NULL, 0, NULL);
		mciSendString("close intro", NULL, 0, NULL);
		mciSendString("close bullet", NULL, 0, NULL);
	}

	void RewindAndStop(const char*alias){
		char cmd[256];
		sprintf_s(cmd, "stop %s", alias);
		mciSendString(cmd, NULL, 0, NULL);
		sprintf_s(cmd, "seek %s to start", alias);
		mciSendString(cmd, NULL, 0, NULL);
	}


	void PlayGameMusic(){
		RewindAndStop("game");
		mciSendString("play game repeat", NULL, 0, NULL);
	}

	void StopGameMusic(){
		RewindAndStop("game");
	}

	void PlayIntroMusic(){
		RewindAndStop("intro");
		mciSendString("play intro repeat", NULL, 0, NULL);
		printf("Running intro music");
	}

	void StopIntroMusic(){
		RewindAndStop("intro");
	}

	void PlayBulletMusic(){
		RewindAndStop("bullet");
		mciSendString("play bullet repeat", NULL, 0, NULL);
	}

	void StopBulletMusic(){
		RewindAndStop("bullet");
	}
	typedef struct {
		int x, y;      // wall position (in map coordinates)
		int w, h;      // wall width & height
	} Wall;

	Wall walls[100];
	int wallCount = 0;

	void addWall(int x, int y, int w, int h) {
		if (wallCount < 100) {
			Wall p = { x, y, w, h };
			walls[wallCount] = p;
			wallCount++;
		}
	}
	void level1walls()
	{


		addWall(0, 130, 30, 1228);
		addWall(40, 300, 120 - 15, 100);
		addWall(210, 160, 50, 85);
		addWall(340, 109, 100, 136);
		addWall(104, 33, 164, 52);
		addWall(265, 361, 80 + 50, 30);
		addWall(55, 160, 49, 70); // left lower side room
		addWall(30, 590, 380, 40);
		addWall(255, 630, 155, 50);
		addWall(30, 805, 40, 164);
		addWall(150, 806, 40, 164);// left side bed 
		addWall(404, 262, 33 - 15, 140);
		addWall(401, 38, 40 - 20, 73);
		addWall(90, 627, 70 - 10, 67 - 10); //( TV left upside corner )
		addWall(97, 807, 55, 165);
		addWall(263, 359, 130, 35);
		addWall(400, 43, 25, 350);
		addWall(37, 358, 115, 33);
		addWall(35, 305, 125, 55);
		addWall(560, 35, 30, 125);
		addWall(560, 280, 30, 125);
		addWall(600, 375, 360, 30);
		addWall(705, 320, 155, 55);
		addWall(705, 35, 155, 55);
		addWall(617, 490, 33, 125);
		addWall(617, 720, 33, 125);
		addWall(665, 815, 295, 35);
		addWall(740, 745, 160, 55);
		addWall(910, 570, 50, 160);
		addWall(630, 495, 330, 35);
		addWall(700, 540, 190, 45);
		addWall(345, 110, 55, 160);
		addWall(35, 300, 120, 50);
		addWall(55, 165, 45, 60);
		addWall(100, 40, 165, 38);
		addWall(0, 0, 25, 1000);
		addWall(35, 960, 965, 35);
		addWall(35, 810, 45, 157);
		addWall(150, 810, 45, 155);
		addWall(255, 912, 110, 50);
		addWall(370, 835, 30, 125);
		addWall(90, 640, 55, 50);
		addWall(250, 630, 115, 50);
		addWall(37, 590, 363, 35);
		addWall(271, 845, 75, 25);
		addWall(213, 161, 35, 77);
		addWall(965, 0, 35, 1000);
		addWall(0, 0, 1000, 30);
	}

	int isColliding(int px, int py, int pw, int ph, Wall w) {
		if (px < w.x + w.w && px + pw > w.x && py < w.y + w.h && py + ph > w.y) {
			return 1; // collides
		}
		return 0;
	}
	int canMove(int testX, int testY) {
		for (int i = 0; i < wallCount; i++) {
			if (isColliding(testX, testY, p_width, p_height, walls[i])) {
				return 0; // collision
			}
		}
		return 1; // free to move
	}
	double calculateAngle(int x1, int y1, int x2, int y2) {
		double dx = x2 - x1;
		double dy = y2 - y1;
		double angle = atan2(dy, dx) * (180 / 3.1416);
		return angle;
	}
	void rotation() {
		degree = calculateAngle(p_mouseX, p_mouseY, m_centerX, m_centerY);
		if (degree < 0) {
			degree += 360;
		}
		frameIndex = (int)degree / 10;
		if (frameIndex >= 36) frameIndex = 35;
		if (frameIndex <= 0) frameIndex = 0;
		iShowImage(m_centerX, m_centerY, 70, 70, heroRotation[frameIndex]);
	}
	void resetGame() {
		// Reset player
		playerHealth = 5;
		currentHealthIndex = playerHealth;
		selectedCharacter = 0;

		// Reset map
		map_x = -120;
		map_y = 320;

		// Reset bullets
		bulletCount = 0;
		for (int i = 0; i < 100; i++) {
			bullets[i].active = false;
		}

		// Reset flags
		isPaused = false;
		zombieAttacking = false;
		zombieAttackIndex = 0;
		hitcount = 0;
	}
	void hoverButton(){
		if (gameState == 0) {
			if (hoveredButton == -1) {
				iShowImage(0, 0, s_width, s_height, menu); // Default menu
			}
			else if (hoveredButton == 0){
				iShowImage(0, 0, s_width, s_height, startImage); // start
			}
			else if (hoveredButton == 1){
				iShowImage(0, 0, s_width, s_height, optionImage); // options
			}
			else if (hoveredButton == 2){
				iShowImage(0, 0, s_width, s_height, creditImage); // credits
			}
			else if (hoveredButton == 3){
				iShowImage(0, 0, s_width, s_height, exitImage); // exit
			}
		}
	}

	void loadHealthBar()
	{
		char hb[100];
		for (int i = 0; i < 6; i++)
		{
			sprintf_s(hb, "assets/Healthbar/Healthbar%d.png", i);
			healthBar[i] = iLoadImage(hb);
		}


	}

	#endif