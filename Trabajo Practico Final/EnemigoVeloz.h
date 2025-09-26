#pragma once
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include "Enemigos.h"

using namespace sf;

class EnemigoVeloz : public Enemigos {

	Vector2f aceleracion;

	Clock DelaySalida;
	int delay_aparicion;

public:

	EnemigoVeloz();

	void PosicionarEnemigo(int num);
	void MovimientoEnemigo();

	void ReiniciarDelay() { DelaySalida.restart(); }
	int TiempoDelay() { delay_aparicion = DelaySalida.getElapsedTime().asSeconds(); return delay_aparicion; }

	~EnemigoVeloz() {};

};
