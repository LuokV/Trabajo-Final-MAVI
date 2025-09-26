#pragma once
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

using namespace sf;

class Vida {

	Texture tex_heart;
	Sprite spr_heart;

public:

	Vida() {

		tex_heart.loadFromFile("assets/PlayerHeart.png");
		spr_heart.setTexture(tex_heart);

		spr_heart.setScale(0.09f, 0.09f);
		spr_heart.setOrigin(tex_heart.getSize().x / 2, tex_heart.getSize().y / 2);
	
	}

	void PosicionarVidas(int x, int y) {
	
		spr_heart.setPosition(x,y);
	
	}

	void DibujarVidas(RenderWindow* wnd) {
	
		wnd->draw(spr_heart);
	
	}

	~Vida(){}

};
