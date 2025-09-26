#pragma once
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include "Enemigos.h"

using namespace sf;

class EnemigoGrande : public Enemigos {

	Clock DelaySalida;
	int delay_aparicion;

public:

	EnemigoGrande() : Enemigos(4) {

		text_enemigo.loadFromFile("assets/EnemyAlienBIG.png");
		spr_enemigo.setTexture(text_enemigo);

		spr_enemigo.setScale(0.2f, 0.2f);
		spr_enemigo.setOrigin(text_enemigo.getSize().x / 2.0f, text_enemigo.getSize().y / 2.0f);

		delay_aparicion = 0;
		tipo_movimiento = rand() % 2 + 1;

		vel_enemigo.x = 0;
		vel_enemigo.y = 0;
		tiempo_enemigo = 0;

	}

	void PosicionarEnemigo() {
	
		switch (tipo_movimiento)
	{
	case 1: //En eje X

		posicion_enemigo.x = -50.0f + rand() % 1200;

		while (posicion_enemigo.x < 900.0f && posicion_enemigo.x > -20.0f) { posicion_enemigo.x = -50.0f + rand() % 1200; }

		posicion_enemigo.y = 50.0f + rand() % 500+1;

		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		if (posicion_enemigo.x < 100) { vel_enemigo.x = 100.0f; spr_enemigo.setRotation(-90.0f); }
		if (posicion_enemigo.x > 700) { vel_enemigo.x = -100.0f; spr_enemigo.setRotation(90.0f); }

		break;

	case 2: //En eje Y

		posicion_enemigo.y = -50.0f + rand() % 1000;

		while (posicion_enemigo.y < 900 && posicion_enemigo.y > -30.0f) { posicion_enemigo.y = -50.0f + rand() % 1000; }

		posicion_enemigo.x = 50.0f + rand() % 700;

		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		if (posicion_enemigo.y < 100) { vel_enemigo.y = 100.0f; spr_enemigo.setRotation(0.0f); }
		if (posicion_enemigo.y > 600) { vel_enemigo.y = -100.0f; spr_enemigo.setRotation(-180.0f); }

		break;
	}
	
	};

	void MovimientoEnemigo() {
	
		tiempo_enemigo = reloj_enemigo.restart().asSeconds();

		switch (tipo_movimiento)
		{
		case 1:

			//Reposicionamiento del movimiento en eje X al pasar limites
			if (posicion_enemigo.x < -20.0f || posicion_enemigo.x > 1000.0f) { tipo_movimiento = rand() % 2 + 1; PosicionarEnemigo(); ReiniciarVida(4); }

			posicion_enemigo.x += vel_enemigo.x * tiempo_enemigo;
			spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

			break;

		case 2:

			//Reposicionamiento del movimiento en eje Y al pasar limites
			if (posicion_enemigo.y < -20.0f || posicion_enemigo.y > 900.0f) { tipo_movimiento = rand() % 2 + 1; PosicionarEnemigo(); ReiniciarVida(4); }

			posicion_enemigo.y += vel_enemigo.y * tiempo_enemigo;
			spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

			break;
		}
	
	};

	void ReiniciarDelay() { DelaySalida.restart(); }
	int TiempoDelay() { delay_aparicion = DelaySalida.getElapsedTime().asSeconds(); return delay_aparicion; }

	~EnemigoGrande() {}

};