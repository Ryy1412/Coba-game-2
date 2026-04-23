#include <cstdlib>
#include <ctime>
#include <string>
#include <sl.h>

int main() {
	slWindow(800, 600, "Hello World", false);

	int imgpesawat = slLoadTexture("D:\\coba coba\\coba\\pesawat.png");
	int imgmeteor = slLoadTexture("D:\\coba coba\\coba\\Asteroid.png");
	int fnt = slLoadFont("D:\\coba coba\\coba\\SpaceNova-6Rpd1.otf");
	

	float pospesawatX = 400;
	float pospesawatY = 600;
	float velpesawatY = 0;

	float posmeteorX = 400;
	float posmeteorY = 600;

	float gForce = -0.098;

	int life = 3;
	bool gameOver = false;

	srand(static_cast<unsigned int>(time(0)));

	while (!slShouldClose()) {

		if (!gameOver) {
			posmeteorX -= 2;
			if (posmeteorX < -128) {

				posmeteorX = 950;

				int rnd = rand() % 3 + 1;
				posmeteorY = 150 * rnd;
			}

			velpesawatY += gForce;
			pospesawatY += velpesawatY;

			if (pospesawatY <= 0) {
				pospesawatY = 300;
				velpesawatY = 0;

				if (life > 0)
					life--;

				if (life == 0)
					gameOver = true;
			}

			if (slGetKey(32)) {
				velpesawatY = 3;
			}
		}

		

		slSetForeColor(1, 1, 1, 1);
		slSprite(imgpesawat, pospesawatX, pospesawatY, 101, 141);
		slSprite(imgmeteor, posmeteorX, posmeteorY, 225, 225);

		slSetFont(fnt, 24);
		slText(50, 550, "LIFE: ");
		slText(150, 550, std::to_string(life).c_str());

		if (gameOver) {
			slSetForeColor(1, 0, 0, 1);
			slSetFont(fnt, 48);
			slText(300, 300, "GAME OVER !");
		}

		slRender();
	}

	slClose();

	return 0;
}