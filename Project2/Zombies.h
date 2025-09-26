	#ifndef ZOMBIES_H
	#define ZOMBIES_H
	#include "Utils.h"
	#include"Variables.h"
	#include"Bullet.h"
	typedef struct {
		int x, y;
		int speed;
		int state;
		bool active;
	} Zombie;

	Zombie zombies[7];
	int zombiecount = 0;
	void spawn(int x, int y, int speed, int state) {
		if (zombiecount < 10) {
			zombies[zombiecount] = { x, y, speed, state, true };
			prev_dx[zombiecount] = 0;
			prev_dy[zombiecount] = 0;
			zombiecount++;
		}
	}
	void zombieSpawn() {
		spawn(40,700, 4, 0);//upper left room zombie
		spawn(118, 88, 4, 0); //lower left room zombie
		spawn(910, 270, 4, 0);
		spawn(692, 140, 4, 0);
		spawn(678, 749, 3, 0);
		spawn(146, 540, 3, 0);
		spawn(690, 430, 3, 0);
	}
	int canMoveZombie(int testX, int testY) {
		for (int i = 0; i < wallCount; i++) {
			if (isColliding(testX, testY, 50, 50, walls[i])) {
				return 0;
			}
		}
		return 1;
	}
	void checkBulletZombieCollision() {
		for (int i = 0; i < bulletCount; i++) {
			if (!bullets[i].active) continue;


			int bx = bullets[i].x;
			int by = bullets[i].y;
			int bw = 40;
			int bh = 40;

			for (int j = 0; j < zombiecount; j++) {
				if (!zombies[j].active) continue;

				int zx = zombies[j].x;
				int zy = zombies[j].y;
				int zw = 50;
				int zh = 50;


				if (bx < zx + zw && bx + bw > zx &&
					by < zy + zh && by + bh > zy) {

					// Hit detected - deactivate both
					bullets[i].active = false;
					zombies[j].active = false;

					// Debug print to confirm
					
					break;
				}
			}
		}
	}
	void loadZombie(){
		zombieImage = iLoadImage("assets/zombie.png");

		char path[100];
		for (int i = 0; i < 9; i++) {
			sprintf_s(path, "assets/skeleton_attack_%d.png", i);
			zombieAttackFrames[i] = iLoadImage(path);
		}
	} 
	void updateZombies()
	{
		int playerMapX = -map_x + m_centerX;
		int playerMapY = -map_y + m_centerY;



		bool anyAlive = false;
		bool anyAttacking = false;

		for (int i = 0; i < zombiecount; i++) {
			if (!zombies[i].active) continue;

			anyAlive = true;

			Zombie* z = &zombies[i];
			z->state = 0;
			// Distance to player
			int dx = playerMapX - z->x;
			int dy = playerMapY - z->y;
			float distance = sqrtf(dx * dx + dy * dy);

			if (distance < 120) {
				z->state = 1; // Start chasing
				if (distance < 50) {
					z->state = 2;
					zombieAttacking = true;
				}
				else {
					zombieAttacking = false;
				}

			}
			else {
				z->state = 0; // Idle
			}
			if (z->state == 0){
				bool moved = false;
				if (z->x<target_x[i] && canMoveZombie(z->x + z->speed, z->y)){
					z->x += z->speed;
					moved = true;

				}
				if (z->x>target_x[i] && canMoveZombie(z->x - z->speed, z->y)){
					z->x -= z->speed;
					moved = true;
				}
				if (z->y < target_y[i] && canMoveZombie(z->x, z->y + z->speed)){
					z->y += z->speed;
					moved = true;
				}
				if (z->y>target_y[i] && canMoveZombie(z->x, z->y - z->speed)){
					z->y -= z->speed;
					moved = true;
				}
				if (!moved){
					if (target_x[i] == patrol_x1[i] && target_y[i] == patrol_y1[i]){
						target_x[i] = patrol_x2[i];
						target_y[i] = patrol_y2[i];
					}
					else{
						target_x[i] = patrol_x1[i];
						target_y[i] = patrol_y1[i];
					}
				}
				//after reaching target
				if (abs(z->x - target_x[i]) < 10 && abs(z->y - target_y[i])<10){
					if (target_x[i] == patrol_x1[i] && target_y[i] == patrol_y1[i]){
						target_x[i] = patrol_x2[i];
						target_y[i] = patrol_y2[i];
					}
					else{
						target_x[i] = patrol_x1[i];
						target_y[i] = patrol_y1[i];
					}
				}
			}
			if (z->state == 1) {

				if (z->state == 1) {
					if (dx > 0 && canMoveZombie(z->x + z->speed, z->y)) z->x += z->speed;
					if (dx < 0 && canMoveZombie(z->x - z->speed, z->y)) z->x -= z->speed;
					if (dy > 0 && canMoveZombie(z->x, z->y + z->speed)) z->y += z->speed;
					if (dy < 0 && canMoveZombie(z->x, z->y - z->speed)) z->y -= z->speed;
				}
			}
			if (z->state == 2) {
				anyAttacking = true;
			}
		}

		zombieAttacking = anyAttacking;

	
		if (!anyAlive && !levelCleared) {
			allZombiesDead = true;
			
		}
		}

	void patrollingZ(int i, int x, int y){
		target_x[i] = x;
		target_y[i] = y;

	}
	void patrolRoute(){

		// First 4 zombies
		patrol_x1[0] = 40;  patrol_y1[0] = 700;  // Corner A
		patrol_x2[0] = 371; patrol_y2[0] = 792;  // Corner B
		target_x[0] = patrol_x1[0]; target_y[0] = patrol_y1[0];

		patrol_x1[1] = 118;  patrol_y1[1] = 88;
		patrol_x2[1] = 338; patrol_y2[1] = 359;
		target_x[1] = patrol_x1[1]; target_y[1] = patrol_y1[1];

		patrol_x1[2] = 910;  patrol_y1[2] = 270;
		patrol_x2[2] = 692; patrol_y2[2] = 270;
		target_x[2] = patrol_x1[2]; target_y[2] = patrol_y1[2];

		patrol_x1[3] = 692;  patrol_y1[3] = 140;
		patrol_x2[3] = 955; patrol_y2[3] = 140;
		target_x[3] = patrol_x1[3]; target_y[3] = patrol_y1[3];


		patrol_x1[4] = 678; patrol_y1[4] = 749;
		patrol_x2[4] = 862; patrol_y2[4] = 597;
		target_x[4] = patrol_x1[4]; target_y[4] = patrol_y1[4];
	
		patrol_x1[5] = 146; patrol_y1[5] = 540;
		patrol_x2[5] = 146; patrol_y2[5] = 405;
		target_x[5] = patrol_x1[5]; target_y[5] = patrol_y1[5];

		patrol_x1[6] = 690; patrol_y1[6] = 430;
		patrol_x2[6] = 960; patrol_y2[6] = 430;
		target_x[6] = patrol_x1[6]; target_y[6] = patrol_y1[6];
	}
	void regHit(){
		hitcount++;
		if (hitcount == 2) {
			playerHealth -= 1;
			if (playerHealth < 0) playerHealth = 0;

			currentHealthIndex = playerHealth;
			hitcount = 0;
		}
		if (playerHealth <= 0){
			gameState = 5;
			isPaused = false;
		}

	}
	void updateAttackFrame() {
		if (levelCleared) return;
		if (zombieAttacking) {
			zombieAttackIndex++;

			if (zombieAttackIndex >= 9) {
				zombieAttackIndex = 0;
			}


			if (zombieAttacking && zombieAttackIndex == 5) {
				regHit();
			}
		}
	}
	void zombieShow(){
		for (int i = 0; i < zombiecount; i++)
		{
			Zombie* z = &zombies[i];
			if (!z->active) continue;
			if (z->state == 2)
			{
				iShowImage(z->x + map_x, z->y + map_y, 50, 50, zombieAttackFrames[zombieAttackIndex]);
			}
			else
			{
				z->state = 1;
			}
		}



		for (int i = 0; i < zombiecount; i++)
		{
			double px = target_x[i] - zombies[i].x;
			double py = target_y[i] - zombies[i].y;
			double an = atan2(px, py)*(180 / 3.1416);
			if (zombies[i].active)
			{
				iShowImage(zombies[i].x + map_x, zombies[i].y + map_y, 50, 50, zombieImage);
			}
		}
	}

	bool deadZombies(){
		for (int i = 0; i < zombiecount; i++) {
			if (zombies[i].active) {
				return false;

			}
			return true;
		}
	}

	#endif