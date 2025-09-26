#pragma once
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

using namespace sf;

class Bala {

	Texture tex_bala;
	Sprite spr_bala;

	float vel_balax{};
	float vel_balay{};

	Vector2f pos_bala;

	Clock reloj_bala;
	float tiempo_bala{};

	bool bala_dibujar;
	bool colisionbala;
	bool bala_enpantalla;
	
public:

	Bala() {

		tex_bala.loadFromFile("assets/bala.png");
		spr_bala.setTexture(tex_bala);
		spr_bala.setScale(0.05f, 0.05f);
		spr_bala.setOrigin(tex_bala.getSize().x / 2.f, tex_bala.getSize().y / 2.f);

		bala_dibujar = true; // esta bandera evita dibujar fuera de los limites de la pantalla
		colisionbala = false;
		bala_enpantalla = false;

		pos_bala.x = 2000; 
		pos_bala.y = 2000;
	}


	void Dibujar_bala(RenderWindow *wnd) {
		
		MovimientoBala(wnd);
		if (bala_dibujar && !colisionbala && bala_enpantalla ) {  wnd->draw(spr_bala); }
	
	}


	void Disparo(Vector2f nave_pos, float nave_rot) {
	
		if (nave_rot == 270.0f) { //A

			pos_bala.x = nave_pos.x - 35.0f;
			pos_bala.y = nave_pos.y;

			vel_balax = -500.0f;
			vel_balay = 0.0f;

		}

		if (nave_rot == 90.0f) { //D

			pos_bala.x = nave_pos.x + 35.0f;
			pos_bala.y = nave_pos.y;

			vel_balax = 500.0f;
			vel_balay = 0.0f;

		}

		if (nave_rot == 0.0f) { //W

			pos_bala.x = nave_pos.x;
			pos_bala.y = nave_pos.y - 30.f;

			vel_balax = 0.0f;
			vel_balay = -500.0f;

		}

		if (nave_rot == 180.0f) { //S

			pos_bala.x = nave_pos.x;
			pos_bala.y = nave_pos.y + 30.0f;

			vel_balax = 00.0f;
			vel_balay = 500.0f;

		}

		reloj_bala.restart();
	
	}


	void MovimientoBala(RenderWindow* wnd) {

		tiempo_bala = reloj_bala.restart().asSeconds();
		
		pos_bala.x += vel_balax * tiempo_bala;
		pos_bala.y += vel_balay * tiempo_bala;
		spr_bala.setPosition(pos_bala);
		
		if (pos_bala.x > wnd->getSize().x || pos_bala.x < 0.0f || pos_bala.y > wnd->getSize().y || pos_bala.y < 0.0f) { bala_dibujar = false; }
		else { bala_dibujar = true; }
	
	}


	FloatRect AreaBala() {
	
		FloatRect area = spr_bala.getGlobalBounds();

		return area;

	}


	void BalaEnPantalla(bool colision, bool balavisible) {

		colisionbala = colision;
		bala_enpantalla = balavisible;
		
	}


	bool EstadoBala() {
	
		return bala_enpantalla;

	}


	~Bala() {}

};