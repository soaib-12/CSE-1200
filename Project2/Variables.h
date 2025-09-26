#ifndef VARIABLES_H
#define VARIABLES_H


int player_x = 50;		//player's x co 
int player_y = 50;		//player's y co
int p_width = 50;		//player width
int p_height = 50;		// player height
int map_x = -120;		//map's x
int map_y = 320;		//map's y
int PlayerSpeed = 5;
int c_centerx = 0;
int c_centery = 0;
int p_mouseX;
int p_mouseY;
int frameIndex;
int menu;
int charselection;
double degree;
int gameState = 0;
int options;
int credits;
int zombieImage;
int selectedCharacter = 0;
int heroRotation[36];
int target_x[10];
int target_y[10];
int patrol_x1[10];
int patrol_y1[10];
int patrol_x2[10];
int patrol_y2[10];
int prev_dx[10];
int prev_dy[10];
int maxHealth = 5;
int gameOverImage;
int hitcount = 0;
int healthBar[6];
int currentWeapon = 0;
int bulletAr[4];
int playerHealth = maxHealth;   // Player starts with 100 HP
int zombieAttackFrames[9];		// stores 9 attack images
int zombieAttackIndex = 0;		// current frame
bool zombieAttacking = false;
bool isPaused = false;
int currentHealthIndex = 5;
int pauseButtonImage;
int pauseMenuImage;
int hoveredButton = -1;
int startImage;
int optionImage;
int creditImage;
int exitImage;
bool levelCleared = false;  // 0 = not cleared, 1 = cleared

int levelClearedImage;
bool playerAtEnd = false;
bool allZombiesDead = false;
struct Bullet {
	double x, y;    // Position
	double dx, dy;  // Direction
	double speed;   // Speed
	bool active;
	int type;
	int frame;		// Is bullet active
};

Bullet bullets[100]; // Max 100 bullets
int bulletCount = 0;

#endif

