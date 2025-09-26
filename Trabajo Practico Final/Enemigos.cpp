#include "Enemigos.h"

//El enemigo default es el ROJO

Enemigos::Enemigos() {

	vida = 2;

	text_enemigo.loadFromFile("assets/EnemyAlienRED.png");
	spr_enemigo.setTexture(text_enemigo);

	spr_enemigo.setScale(0.2f,0.2f);
	spr_enemigo.setOrigin(text_enemigo.getSize().x/2.0f,text_enemigo.getSize().y/2.0f);

	tipo_movimiento = rand() % 2+1;

	vel_enemigo.x = 0;
	vel_enemigo.y = 0;
	tiempo_enemigo = 0;
	
}

void Enemigos::DibujarEnemigo(RenderWindow* wnd) {

	MovimientoEnemigo();

	wnd->draw(spr_enemigo); 

}

void Enemigos::PosicionarEnemigo() {

	switch (tipo_movimiento)
	{
	case 1: //En eje X

		posicion_enemigo.x = -10.0f + rand() % 900;

		while (posicion_enemigo.x < 800.0f && posicion_enemigo.x > 0.0f) { posicion_enemigo.x = -10.0f + rand() % 900; }

		posicion_enemigo.y = 50.0f + rand() % 500+1;

		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		if (posicion_enemigo.x < 100) { vel_enemigo.x = 200.0f; spr_enemigo.setRotation(-90.0f); }
		if (posicion_enemigo.x > 700) { vel_enemigo.x = -200.0f; spr_enemigo.setRotation(90.0f); }

		break;

	case 2: //En eje Y

		posicion_enemigo.y = -10.0f + rand() % 700;

		while (posicion_enemigo.y < 600 && posicion_enemigo.y > 0.0f) { posicion_enemigo.y = -10.0f + rand() % 700; }

		posicion_enemigo.x = 50.0f + rand() % 700;

		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		if (posicion_enemigo.y < 100) { vel_enemigo.y = 200.0f; spr_enemigo.setRotation(0.0f); }
		if (posicion_enemigo.y > 600) { vel_enemigo.y = -200.0f; spr_enemigo.setRotation(-180.0f); }

		break;
	}
	
}

void Enemigos::MovimientoEnemigo() {

	tiempo_enemigo = reloj_enemigo.restart().asSeconds();

	switch (tipo_movimiento)
	{
	case 1:

		//Reposicionamiento del movimiento en eje X al pasar limites
		if (posicion_enemigo.x < -20.0f || posicion_enemigo.x > 1000.0f) { tipo_movimiento = rand() % 2 + 1; PosicionarEnemigo(); ReiniciarVida(2); }

		posicion_enemigo.x += vel_enemigo.x * tiempo_enemigo;
		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;

	case 2:

		//Reposicionamiento del movimiento en eje Y al pasar limites
		if (posicion_enemigo.y < -20.0f || posicion_enemigo.y > 900.0f) { tipo_movimiento = rand() % 2+1; PosicionarEnemigo(); ReiniciarVida(2); }

		posicion_enemigo.y += vel_enemigo.y * tiempo_enemigo;
		spr_enemigo.setPosition(posicion_enemigo.x, posicion_enemigo.y);

		break;
	}

}

bool Enemigos::ColisionesEnemigo(FloatRect area2) {

	FloatRect area_enemiga = spr_enemigo.getGlobalBounds();

	return area_enemiga.intersects(area2);

}

FloatRect Enemigos::AreaEnemigo() {

	FloatRect area = spr_enemigo.getLocalBounds();

	return area;

}

