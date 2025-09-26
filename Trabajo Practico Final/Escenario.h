#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

using namespace sf;

class Escenario {

	Texture tex_fondo;
	Sprite spr_fondo;


	float escalaX, escalaY;
	float anchofondo, altofondo;


public:

	Escenario(RenderWindow * wnd) {

	
	 tex_fondo.loadFromFile("assets/space.jpg");
	 spr_fondo.setTexture(tex_fondo);
	
	 anchofondo = (float)tex_fondo.getSize().x;
	 altofondo = (float)tex_fondo.getSize().y;

	 escalaX = wnd->getSize().x / anchofondo;
	 escalaY = wnd->getSize().y / altofondo;

	 spr_fondo.setScale(escalaX,escalaY);
	
	 }

	void Dibujar(RenderWindow *wnd){ wnd->draw(spr_fondo); }

	~Escenario() {}

};
