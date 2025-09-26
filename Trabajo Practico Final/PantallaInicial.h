#pragma once
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

using namespace sf;

class PantallaInicio {

	Font fuente;

	Text Titulo;
	Text CondicionVictoria;
	Text TeclasMovimiento;
	Text TeclaDisparo;
	Text ContinuarJuego;


public:

	PantallaInicio() {
	
		fuente.loadFromFile("assets/arial.ttf");

		Titulo.setFont(fuente);
		Titulo.setFillColor(Color::White);
		Titulo.setCharacterSize(40);
		Titulo.setPosition(320.0f, 100.0f);
		Titulo.setString("Indomito");

		CondicionVictoria.setFont(fuente);
		CondicionVictoria.setFillColor(Color::White);
		CondicionVictoria.setCharacterSize(30);
		CondicionVictoria.setPosition(140.0f, 200.0f);
		CondicionVictoria.setString("Resiste 30s matando Enemigos");

		TeclasMovimiento.setFont(fuente);
		TeclasMovimiento.setFillColor(Color::White);
		TeclasMovimiento.setCharacterSize(30);
		TeclasMovimiento.setPosition(140.0f, 250.0f);
		TeclasMovimiento.setString("Movimiento con: [A][W][S][D] ");

		TeclaDisparo.setFont(fuente);
		TeclaDisparo.setFillColor(Color::White);
		TeclaDisparo.setCharacterSize(30);
		TeclaDisparo.setPosition(140.0f, 300.0f);
		TeclaDisparo.setString("Disparo: [K]");

		ContinuarJuego.setFont(fuente);
		ContinuarJuego.setFillColor(Color::White);
		ContinuarJuego.setCharacterSize(30);
		ContinuarJuego.setPosition(140.0f, 350.0f);
		ContinuarJuego.setString("[Enter] para continuar, [Esc] para salir");

	}

	void DibujarTextosIniciales(RenderWindow *wnd) {
	
		wnd->draw(Titulo);
		wnd->draw(CondicionVictoria);
		wnd->draw(TeclasMovimiento);
		wnd->draw(TeclaDisparo);
		wnd->draw(ContinuarJuego);

	}

	~PantallaInicio() {};


};
