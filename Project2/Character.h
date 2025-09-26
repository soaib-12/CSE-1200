	#ifndef CHARACTER_H
	#define CHARACTER_H
	#include "Utils.h"

	void heroLoad() {
		char heroImages[100];

		for (int i = 0; i < 36; i++) {
			if (selectedCharacter == 1) { // SOAP
				sprintf_s(heroImages, "assets/soap/soap%d.png", i);

			}
			else if (selectedCharacter == 2) { // GHOST
				sprintf_s(heroImages, "assets/ghost/ghost%d.png", i);
			
			}
			else if (selectedCharacter == 3) { // PRICE
				sprintf_s(heroImages, "assets/price/price_%d.png", i);
			}
			else { 
				sprintf_s(heroImages, "assets/Hero%d.png", i);
			}

			heroRotation[i] = iLoadImage(heroImages);
		}
	}

	void characterSelection(int mx, int my){
		if (gameState == 1 && my >= 20 && my <= 590)
		{
			if (mx >= 20 && mx <= 240)
			{
				selectedCharacter = 1; // SOAP
				heroLoad(); 
				gameState = 2;
			}

			else if (mx >= 275 && mx <= 500)
			{
			
				selectedCharacter = 2;
				heroLoad();// GHOST
				gameState = 2;
			}
			else if (mx >= 520 && mx <= 750)
			{
			
				selectedCharacter = 3;
				heroLoad();// PRICE
				gameState = 2;
			}
		}
	}
	void characterInCenter(int player_x, int player_y)
	{
		c_centerx = player_x + (p_width / 2);
		c_centery = player_y + (p_height / 2);
	}
	#endif