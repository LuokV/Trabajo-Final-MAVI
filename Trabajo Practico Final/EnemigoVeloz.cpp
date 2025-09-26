#include "EnemigoVeloz.h"

EnemigoVeloz::EnemigoVeloz() : Enemigos(1){

	text_enemigo.loadFromFile("assets/EnemyAlienGREEN.png");
	spr_enemigo.setTexture(text_enemigo);

	spr_enemigo.setScale(0.2f, 0.2f);
	spr_enemigo.setOrigin(text_enemigo.getSize().x / 2.0f, text_enemigo.getSize().y / 2.0f);

	aceleracion.x = 50.0f;
	aceleracion.y = 50.0f;

	delay_aparicion = 0;

}

void EnemigoVeloz::PosicionarEnemigo(int num) {

	tipo_movimiento = num;

	switch (tipo_movimiento)
	{
	case 0: //Esquina izquierda superior

		vel_enemigo.x = 200.0f;
		vel_enemigo.y = 200.0f;
		posicion_enemigo.x = -30.0f;
		posicion_enemigo.y = -30.0f;
		spr_enemigo.setRotation(-40);
		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;

	case 1: //Esquina derecha superior

		vel_enemigo.x = -200.0f;
		vel_enemigo.y = 200.0f;
		posicion_enemigo.x = 800.0f;
		posicion_enemigo.y = -30.0f;
		spr_enemigo.setRotation(40);
		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;

	case 2: //Esquina izquierda inferior

		vel_enemigo.x = 200.0f;
		vel_enemigo.y = -200.0f;
		posicion_enemigo.x = -200.0f;
		posicion_enemigo.y = 800.0f;
		spr_enemigo.setRotation(-120);
		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;

	case 3: //Esquina derecha inferior

		vel_enemigo.x = -200.0f;
		vel_enemigo.y = -200.0f;
		posicion_enemigo.x = 1000.0f;
		posicion_enemigo.y = 800.0f;
		spr_enemigo.setRotation(120);
		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;

	}

}

void EnemigoVeloz::MovimientoEnemigo() {

	tiempo_enemigo = reloj_enemigo.restart().asSeconds();

	switch (tipo_movimiento) {
	
	case 0: //Esquina izquierda superior

		if (posicion_enemigo.x > 1000.0f || posicion_enemigo.y > 900.0) {  PosicionarEnemigo(0); ReiniciarVida(1); }

		vel_enemigo.x += aceleracion.x * tiempo_enemigo;
		posicion_enemigo.x += vel_enemigo.x * tiempo_enemigo;

		vel_enemigo.y += aceleracion.y * tiempo_enemigo;
		posicion_enemigo.y += vel_enemigo.y * tiempo_enemigo;

		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;

	case 1: //Esquina derecha superior

		if (posicion_enemigo.x < -20.0f || posicion_enemigo.y > 900.0) { PosicionarEnemigo(1); ReiniciarVida(1); }

		vel_enemigo.x -= aceleracion.x * tiempo_enemigo;
		posicion_enemigo.x += vel_enemigo.x * tiempo_enemigo;

		vel_enemigo.y += aceleracion.y * tiempo_enemigo;
		posicion_enemigo.y += vel_enemigo.y * tiempo_enemigo;

		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;

	case 2: //Esquina izquierda inferior

		if (posicion_enemigo.x > 1000.0f || posicion_enemigo.y < -20.0) { PosicionarEnemigo(2); ReiniciarVida(1); }

		vel_enemigo.x += aceleracion.x * tiempo_enemigo;
		posicion_enemigo.x += vel_enemigo.x * tiempo_enemigo;

		vel_enemigo.y -= aceleracion.y * tiempo_enemigo;
		posicion_enemigo.y += vel_enemigo.y * tiempo_enemigo;

		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;

	case 3: //Esquina derecha inferior

		if (posicion_enemigo.x < -20.0f || posicion_enemigo.y < -20.0) {  PosicionarEnemigo(3); ReiniciarVida(1); }

		vel_enemigo.x -= aceleracion.x * tiempo_enemigo;
		posicion_enemigo.x += vel_enemigo.x * tiempo_enemigo;

		vel_enemigo.y -= aceleracion.y * tiempo_enemigo;
		posicion_enemigo.y += vel_enemigo.y * tiempo_enemigo;

		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;
	
	}

}
