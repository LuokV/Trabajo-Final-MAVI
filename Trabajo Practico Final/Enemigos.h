#pragma once
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>

using namespace sf;

class Enemigos {

protected:

	int vida;

	Texture text_enemigo;
	Sprite spr_enemigo;

	Vector2f posicion_enemigo;
	Vector2f vel_enemigo;

	int tipo_movimiento{};

	Clock reloj_enemigo;
	float tiempo_enemigo{};

public:

	Enemigos();
	Enemigos(int num) { vida = num; };
	virtual void PosicionarEnemigo();
	virtual void MovimientoEnemigo();
	void DibujarEnemigo(RenderWindow *wnd);

	bool ColisionesEnemigo(FloatRect area2);
	FloatRect AreaEnemigo();
	
	void EnemigoHerido() { vida--; if (vida == 0.0f) { vida = 0; } }
	int VidaEnemigo() { return vida; }
	void ReiniciarVida(int nueva_vida) { vida = nueva_vida; }
	void ReiniciarReloj() { reloj_enemigo.restart(); }

	~Enemigos() {};

};