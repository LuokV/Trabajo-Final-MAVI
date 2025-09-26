#include "Jugador.h"

Jugador::Jugador() {

	tex_nave.loadFromFile("assets/nave_jugador.png");
	spr_nave.setTexture(tex_nave);

	sonidobuffer_disparo.loadFromFile("assets/disparo_sonido.wav");
	sonido_disparo.setBuffer(sonidobuffer_disparo);

	spr_nave.setScale(0.2f,0.2f);
	spr_nave.setOrigin(tex_nave.getSize().x/ 2.f, tex_nave.getSize().y / 2.f);

	vidas_jugador = new Vida[3]; //Esto es para la visualizacion grafica
	vidasactuales = 3;

	//Balas
	cargador = new Bala[10];
	contador_balas = 0;

}

void Jugador::Dibujar(RenderWindow *wnd) {

	if (cargador)
	{
		wnd->draw(spr_nave);

		for (int balas = 0; balas < 10; balas++) {

			cargador[balas].Dibujar_bala(wnd);

		}

		for (int vidas = 0; vidas < vidasactuales; vidas++) {

			vidas_jugador[vidas].PosicionarVidas(50.0f + (vidas * 60), 50.0f);
			vidas_jugador[vidas].DibujarVidas(wnd);

		}
	}

}

void Jugador::Posicion(float x, float y) {

	spr_nave.setPosition(x,y);

}

Vector2f Jugador::PosicionActual() {

	return spr_nave.getPosition();

}

void Jugador::Movimientos() {

	if (Keyboard::isKeyPressed(Keyboard::A)) { spr_nave.setPosition(spr_nave.getPosition().x - 5, spr_nave.getPosition().y); 
	
	if (PosicionActual().x < 0 + (spr_nave.getGlobalBounds().width * 0.19f ) ) { spr_nave.setPosition( 0 + (spr_nave.getGlobalBounds().width * 0.19f),PosicionActual().y); }
	spr_nave.setRotation(-90.0f);
	}

	if (Keyboard::isKeyPressed(Keyboard::D)) { spr_nave.setPosition(spr_nave.getPosition().x + 5, spr_nave.getPosition().y); 
	
	if (PosicionActual().x > 800 - (spr_nave.getGlobalBounds().width * 0.19f) ) { spr_nave.setPosition( 800 - (spr_nave.getGlobalBounds().width * 0.19f), PosicionActual().y); }
	spr_nave.setRotation(90.0f);
	} 


	if (Keyboard::isKeyPressed(Keyboard::W)) { spr_nave.setPosition(spr_nave.getPosition().x, spr_nave.getPosition().y - 5); 
	
	if (PosicionActual().y < 0 + (spr_nave.getGlobalBounds().height * 0.19) ) { spr_nave.setPosition(PosicionActual().x, 0 + (spr_nave.getGlobalBounds().height * 0.19) ); }
	spr_nave.setRotation(0.0f);
	}

	if (Keyboard::isKeyPressed(Keyboard::S)) { spr_nave.setPosition(spr_nave.getPosition().x, spr_nave.getPosition().y + 5); 
	
	if (PosicionActual().y > 600 - (spr_nave.getGlobalBounds().height * 0.19)) { spr_nave.setPosition(PosicionActual().x, 600 - (spr_nave.getGlobalBounds().height * 0.19)); }
	spr_nave.setRotation(180.0f);
	}

}

void Jugador::Disparar(Event evt) {

	float delay = delay_disparo.getElapsedTime().asSeconds();

	if (evt.type == Event::KeyPressed && evt.key.code == Keyboard::K) {

		if (delay > 0.2f) {

			sonido_disparo.play();

			cargador[contador_balas].BalaEnPantalla(false, true);
			cargador[contador_balas].Disparo(PosicionActual(), spr_nave.getRotation());

			contador_balas++;
			if (contador_balas > 9) { contador_balas = 0;}

			delay_disparo.restart();

		}

	}
	
}

FloatRect Jugador::AreaJugador() {

	FloatRect area = spr_nave.getGlobalBounds();

	return area;

}

FloatRect Jugador::AreaBalaJugador(int bala) {

	for (int i = 0; i < contador_balas < 10; i++) {

		if (bala == i) { return cargador[i].AreaBala(); }

	}

}


void Jugador::DisparoAEnemigo(int bala, bool colision, bool balavisible) {

	cargador[bala].BalaEnPantalla(colision, balavisible);

}

bool Jugador::BalaVisible(int bala) {

	for (int i = 0; i < contador_balas < 10; i++) {

		if (bala == i) { return cargador[i].EstadoBala(); }

	}

}

int Jugador::VidasActuales() {

	return vidasactuales;

}

void Jugador::VidaPerdida(int golpe) {

	vidasactuales-= golpe;

	if (vidasactuales < 0) { vidasactuales = 0; }

}

void Jugador::AgregarVida(int vidaextra) { vidasactuales += vidaextra; if (vidasactuales > 3) { vidasactuales = 3; } }



Jugador::~Jugador() {

}
