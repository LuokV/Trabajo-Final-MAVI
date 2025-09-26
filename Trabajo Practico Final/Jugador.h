#pragma once
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include "Bala.h"
#include "Vida.h"

using namespace sf;

class Jugador {

	Texture tex_nave;
	Sprite spr_nave;

	Vector2f posicion;

	Vida* vidas_jugador;
	int vidasactuales;
	
	Bala* cargador;
	int contador_balas;
	Clock delay_disparo;

	SoundBuffer sonidobuffer_disparo;
	Sound sonido_disparo;


public:

	Jugador();

	void Dibujar(RenderWindow* wnd);

	void Posicion(float x, float y);
	Vector2f PosicionActual();
	int VidasActuales();

	void Movimientos();
	void Disparar(Event evt);


	FloatRect AreaJugador();
	FloatRect AreaBalaJugador (int bala);
	void DisparoAEnemigo(int bala, bool colision, bool balavisible);
	bool BalaVisible(int bala);
	void VidaPerdida(int golpe);
	void AgregarVida(int vidaextra);


	~Jugador();

};

