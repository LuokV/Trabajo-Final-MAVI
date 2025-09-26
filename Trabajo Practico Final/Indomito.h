#pragma once
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include "PantallaInicial.h"
#include "Escenario.h"
#include "Jugador.h"
#include "Enemigos.h"
#include "EnemigoVeloz.h"
#include "EnemigoGrande.h"

using namespace sf;

class Juego {

	RenderWindow* wnd;
	Event evt;

	Escenario* fondo;

	Enemigos* alienROJO;
	EnemigoVeloz* alienVERDE;
	EnemigoGrande* alienBIG;

	Jugador* jugador_nave;

	PantallaInicio PantallaInicio;

	float posx;

	Clock RelojJuego;
	int reloj_tiempo;

	Clock RelojAparicion;
	int reloj_aparicion;

	Clock delay_golpe;
	int delay_golpejugador;

	//Sonidos
	SoundBuffer sonidobuffer_colision;
	Sound sonido_colision;
	SoundBuffer sonidobuffer_jugador;
	Sound sonido_jugador;
	Music Musica_Fondo;

	//Textos

	Text Texto_Reloj;
	Text Texto_Puntaje;
	Text Texto_FinDelJuego;
	Text Texto_Reintentar;
	Font fuente;
	int Score;
	
	bool InicioJuego;
	bool FinDelJuego;

public:

	Juego();

	//Funciones Principales
	void Actualizar();
	void Eventos();
	void Dibujar();

	//Funciones de interacción entre objetos
	void ColisionEntreEnemigos();
	void ColisionBalas_Enemigos();
	void JugadorHerido();

	//Funciones textos
	void InicializarTextos();
	void ActualizarTextos();
	void DibujarTextos();

	~Juego();

};
