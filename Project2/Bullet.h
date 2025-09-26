	#ifndef BULLET_H
	#define BULLET_H
	#include "Utils.h"
	#include"Variables.h"
	#include <math.h>

	void drawBullets(){
		for (int i = 0; i < bulletCount; i++) {
			if (!bullets[i].active) continue;

			int img = -1;
			if (bullets[i].type >= 0 && bullets[i].type < 4) {
				img = bulletAr[bullets[i].type];

			}

			if (img != -1) {
				iShowImage(bullets[i].x + map_x, bullets[i].y + map_y,
					60, 60, img);
				
			}
		}

	}
	void loadBullets(){
		bulletAr[0] = iLoadImage("assets/bullets/bullet1.png");
		bulletAr[1] = iLoadImage("assets/bullets/bullet2.png");
		bulletAr[2] = iLoadImage("assets/bullets/bullet3.png");
		bulletAr[3] = iLoadImage("assets/bullets/bullet4.png");
	}
	int bulletCollision(double bx, double by, int bw, int bh){
		for (int i = 0; i < wallCount; i++){
			if (isColliding(bx, by, bw, bh, walls[i])){
				return 1;
			}
		}
		return 0;
	}
	void updateBullet(){

		for (int i = 0; i < bulletCount; i++) {
			if (bullets[i].active) {
				bullets[i].x += bullets[i].dx * bullets[i].speed;
				bullets[i].y += bullets[i].dy * bullets[i].speed;
				if (bulletCollision(bullets[i].x, bullets[i].y, 40, 40)){
					bullets[i].active = false;
					continue;
				}
				
				if (bullets[i].x < 0 || bullets[i].x > s_width || bullets[i].y < 0 || bullets[i].y > s_height) {
					bullets[i].active = false;
				}
				
			}
		}
	}
	void bulletGo(int mx, int my){
		double angle = calculateAngle(m_centerX, m_centerY, mx, my);
		double rad = angle * (3.1416 / 180);
		bullets[bulletCount].x = -map_x + m_centerX; // center of player
		bullets[bulletCount].y = -map_y + m_centerY;
		bullets[bulletCount].dx = cos(rad);
		bullets[bulletCount].dy = sin(rad);
		bullets[bulletCount].speed = 10;
		bullets[bulletCount].active = true;
		bullets[bulletCount].type = currentWeapon;
		bullets[bulletCount].frame = 0;
		bulletCount++;
	}
	#endif