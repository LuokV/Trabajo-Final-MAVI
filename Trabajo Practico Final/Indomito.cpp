#include "Indomito.h"

Juego::Juego() {

	wnd = new RenderWindow(VideoMode(800, 600, 32), "Indomito");
	wnd->setFramerateLimit(60);

	fondo = new Escenario(wnd);

	alienROJO = new Enemigos[5];
	alienVERDE = new EnemigoVeloz[4];
	alienBIG = new EnemigoGrande[2];

	jugador_nave = new Jugador;
	jugador_nave->Posicion(wnd->getSize().x/2.f,wnd->getSize().y /2.f); //Posicion Inicial al iniciar el juego

	Score = 0;

	sonidobuffer_colision.loadFromFile("assets/explosion_sonido.wav");
	sonido_colision.setBuffer(sonidobuffer_colision);

	sonidobuffer_jugador.loadFromFile("assets/colision_jugador.wav");
	sonido_jugador.setBuffer(sonidobuffer_jugador);

	Musica_Fondo.openFromFile("assets/musica_fondo.wav");

	InicioJuego = true;
	FinDelJuego = false;

	InicializarTextos();

	Actualizar();
	
}


void Juego::Actualizar() {

	Musica_Fondo.play();
	Musica_Fondo.setLoop(true);

	while (wnd->isOpen()) {

		if (InicioJuego) {

			wnd->clear();
		
			Eventos();
			fondo->Dibujar(wnd);
			PantallaInicio.DibujarTextosIniciales(wnd);

			wnd->display();
		
		}

		if (!FinDelJuego && !InicioJuego) {
			wnd->clear();

			Eventos();
			Dibujar(); // Aca estan todos los llamados a dibujar en pantalla

			wnd->display();

		}

		if (FinDelJuego) {

			wnd->clear();

			fondo->Dibujar(wnd);
			DibujarTextos();
			Eventos();

			wnd->display();

		}

	}

}


void Juego::Dibujar(){

	fondo->Dibujar(wnd);
	jugador_nave->Dibujar(wnd);

	for (int i = 0; i < 5; i++) { 

		alienROJO[i].DibujarEnemigo(wnd); 

	}

	for (int i = 0; i < 4; i++) {
	
		if (reloj_tiempo < 3) { alienVERDE[i].ReiniciarReloj(); }
		if (alienVERDE[i].TiempoDelay() < 4) { alienVERDE[i].ReiniciarReloj(); }
			
			alienVERDE[i].DibujarEnemigo(wnd);

	}

	for (int i = 0; i < 2; i++) {

		if (reloj_tiempo < 15) { alienBIG[i].ReiniciarReloj(); }
		if (alienBIG[i].TiempoDelay() < 5) { alienBIG[i].ReiniciarReloj(); }

		alienBIG[i].DibujarEnemigo(wnd);

	}

	DibujarTextos();

}


void Juego::Eventos() {

	while (wnd->pollEvent(evt)) {


		if (InicioJuego) {

			switch (evt.type) {

			case Event::Closed:
				wnd->close();
				break;

			case Event::KeyPressed:

				if (evt.key.code == Keyboard::Escape) { wnd->close(); }

				if (evt.key.code == Keyboard::Enter) { 
					
					InicioJuego = false; 
					
					RelojJuego.restart();
				
					for (int i = 0; i < 5; i++) {

						alienROJO[i].ReiniciarReloj();
						alienROJO[i].PosicionarEnemigo();
						alienROJO[i].ReiniciarVida(2);

					}

					for (int i = 0; i < 4; i++) {

						alienVERDE[i].ReiniciarReloj();
						alienVERDE[i].PosicionarEnemigo(i);
						alienVERDE[i].ReiniciarVida(1);

					}

					for (int i = 0; i < 2; i++) {

						alienBIG[i].ReiniciarReloj();
						alienBIG[i].PosicionarEnemigo();
						alienBIG[i].ReiniciarVida(4);

					}

					ColisionEntreEnemigos();

				}

				break;

			}

		}


		if (!FinDelJuego && !InicioJuego) {

			switch (evt.type) {

			case Event::Closed:
				wnd->close();
				break;

			case Event::KeyPressed:
				if (evt.key.code == Keyboard::Escape) { wnd->close(); }
				break;

			}

			jugador_nave->Disparar(evt);

		}


		if (FinDelJuego) {
		
			switch (evt.type) {

			case Event::Closed:
				wnd->close();
				break;

			case Event::KeyPressed:

				if (evt.key.code == Keyboard::Escape) { wnd->close(); }

				if (evt.key.code == Keyboard::R) {   

					jugador_nave->Posicion(wnd->getSize().x / 2.f, wnd->getSize().y / 2.f);

					RelojJuego.restart();

					for (int i = 0; i < 5; i++) {

						alienROJO[i].ReiniciarReloj();
						alienROJO[i].PosicionarEnemigo();
						alienROJO[i].ReiniciarVida(2);
					
					}

					for (int i = 0; i < 4; i++) {

						alienVERDE[i].ReiniciarReloj();
						alienVERDE[i].PosicionarEnemigo(i);
						alienVERDE[i].ReiniciarVida(1);

					}

					for (int i = 0; i < 2; i++) {

						alienBIG[i].ReiniciarReloj();
						alienBIG[i].PosicionarEnemigo();
						alienBIG[i].ReiniciarVida(4);

					}

					ColisionEntreEnemigos();

					Score = 0;

					jugador_nave->AgregarVida(3);

					FinDelJuego = false;

				}
				break;

			}
		
		}

	}

	//Eventos sin Buffer

	if (!FinDelJuego && !InicioJuego) {

		ColisionBalas_Enemigos();

		JugadorHerido();

		jugador_nave->Movimientos();

		ActualizarTextos();

		if (jugador_nave->VidasActuales() == 0 || reloj_tiempo > 30) { FinDelJuego = true; }

	}

	if (FinDelJuego) {
	
		ActualizarTextos();
	
	}

}


void Juego::ColisionEntreEnemigos() {

	//Evita superposición de enemigos ROJOS al INICIO

	for (int i = 0; i < 5; i++) {

		for (int j = i + 1; j < 5; j++) {

			if (alienROJO[i].ColisionesEnemigo(alienROJO[j].AreaEnemigo())) { alienROJO[j].ReiniciarReloj(); alienROJO[j].PosicionarEnemigo(); }

		}

	}	

	//Caso simpple para los enemigos BIG
	if (alienBIG[0].ColisionesEnemigo(alienBIG[1].AreaEnemigo())) { alienBIG[1].ReiniciarReloj(); alienBIG[1].PosicionarEnemigo(); }

}


void Juego::ColisionBalas_Enemigos() {

	for (int i = 0; i < 5; i++) {

		for (int j = 0; j < 10; j++) {

			if (alienROJO[i].ColisionesEnemigo(jugador_nave->AreaBalaJugador(j)) && jugador_nave->BalaVisible(j)) {
				
				sonido_colision.play();

				alienROJO[i].EnemigoHerido();

				if (alienROJO[i].VidaEnemigo() == 0) { Score += 5; alienROJO[i].PosicionarEnemigo(); alienROJO[i].ReiniciarVida(2); }
			
				jugador_nave->DisparoAEnemigo(j,true,false); // Indica los valores al colisionar del objeto Bala a traves de la clase jugador
				
			}

		}

	}

	for (int i = 0; i < 4; i++) {

		for (int j = 0; j < 10; j++) {

			if (alienVERDE[i].ColisionesEnemigo(jugador_nave->AreaBalaJugador(j)) && jugador_nave->BalaVisible(j)) {

				sonido_colision.play();

				alienVERDE[i].EnemigoHerido();

				if (alienVERDE[i].VidaEnemigo() == 0) { Score += 10; alienVERDE[i].PosicionarEnemigo(i); alienVERDE[i].ReiniciarVida(1); 
				
				alienVERDE[i].ReiniciarDelay();

				}

				jugador_nave->DisparoAEnemigo(j, true, false); // Indica los valores al colisionar del objeto Bala a traves de la clase jugador

			}

		}

	}

	for (int i = 0; i < 2; i++) {

		for (int j = 0; j < 10; j++) {

			if (alienBIG[i].ColisionesEnemigo(jugador_nave->AreaBalaJugador(j)) && jugador_nave->BalaVisible(j)) {

				sonido_colision.play();

				alienBIG[i].EnemigoHerido();

				if (alienBIG[i].VidaEnemigo() == 0) { Score += 20; alienBIG[i].PosicionarEnemigo(); alienBIG[i].ReiniciarVida(4); alienBIG[i].ReiniciarDelay(); }

				jugador_nave->DisparoAEnemigo(j, true, false); 

			}

		}
	}

}


void Juego::JugadorHerido() {

	delay_golpejugador = delay_golpe.getElapsedTime().asSeconds();

	for (int i = 0; i < 5; i++) {
	
		if (alienROJO[i].ColisionesEnemigo(jugador_nave->AreaJugador()) && delay_golpejugador >= 1.0f ) {
			
			delay_golpe.restart();

			sonido_jugador.play();

			jugador_nave->VidaPerdida(1);

			if (delay_golpejugador < 1.0f) { alienROJO[i].EnemigoHerido(); }

			if (alienROJO[i].VidaEnemigo() == 0) { alienROJO[i].PosicionarEnemigo(); alienROJO[i].ReiniciarVida(2); }

			if (jugador_nave->VidasActuales() == 0) { FinDelJuego = true; }

		}
		
	}

	for (int i = 0; i < 4; i++) {

		if (alienVERDE[i].ColisionesEnemigo(jugador_nave->AreaJugador()) && delay_golpejugador >= 1.0f) {

			delay_golpe.restart();

			sonido_jugador.play();

			jugador_nave->VidaPerdida(1);

			if (delay_golpejugador < 1.0f) { alienVERDE[i].EnemigoHerido(); }

			if (alienVERDE[i].VidaEnemigo() == 0) { alienVERDE[i].PosicionarEnemigo(i); alienVERDE[i].ReiniciarVida(1);	}

			if (jugador_nave->VidasActuales() == 0) { FinDelJuego = true; }

		}

	}

	for (int i = 0; i < 2; i++) {

		if (alienBIG[i].ColisionesEnemigo(jugador_nave->AreaJugador()) && delay_golpejugador >= 1.0f) {

			delay_golpe.restart();

			sonido_jugador.play();

			jugador_nave->VidaPerdida(1);

			if (delay_golpejugador < 1.0f) { alienBIG[i].EnemigoHerido(); }

			if (alienBIG[i].VidaEnemigo() == 0) { alienBIG[i].PosicionarEnemigo(); alienBIG[i].ReiniciarVida(4); }

			if (jugador_nave->VidasActuales() == 0) { FinDelJuego = true; }

		}

	}

}


//---------------
//Apartado para el manejo de los Textos que aparecen en el juego


void Juego::InicializarTextos(){

	fuente.loadFromFile("assets/arial.ttf");

//Textos mientras se juega
	Texto_Reloj.setFont(fuente);
	Texto_Reloj.setFillColor(Color::White);
	Texto_Reloj.setCharacterSize(40);
	Texto_Reloj.setPosition(wnd->getSize().x / 2.f, 20.0f);

	Texto_Puntaje.setFont(fuente);
	Texto_Puntaje.setFillColor(Color::White);
	Texto_Puntaje.setCharacterSize(40);
	Texto_Puntaje.setPosition(700.0f, 20.0f);

//Textos al finalizar el juego
	Texto_FinDelJuego.setFont(fuente);
	Texto_FinDelJuego.setFillColor(Color::White);
	Texto_FinDelJuego.setCharacterSize(30);
	Texto_FinDelJuego.setPosition(190.0f, 200.0f);

	Texto_Reintentar.setFont(fuente);
	Texto_Reintentar.setFillColor(Color::White);
	Texto_Reintentar.setCharacterSize(30);
	Texto_Reintentar.setPosition(100.0f, 250.0f);

}


void Juego::ActualizarTextos() {

	if (!FinDelJuego) {

		char tiempo[100];
		reloj_tiempo = (int)RelojJuego.getElapsedTime().asSeconds();
		_itoa_s(reloj_tiempo, tiempo, 10);
		Texto_Reloj.setString(tiempo);

		char puntaje[100];
		_itoa_s(Score, puntaje, 10);
		Texto_Puntaje.setString(puntaje);
	}

	if (FinDelJuego) { 

		if (jugador_nave->VidasActuales() == 0) {

			Texto_FinDelJuego.setString("Ha Perdido, desea reintentar? ");
		}

		if (reloj_tiempo > 30 && jugador_nave->VidasActuales() > 0 && Score > 200) {

			Texto_FinDelJuego.setString("Ha Ganado!! Buen Puntaje!!");

		}

		if (reloj_tiempo > 30 && jugador_nave->VidasActuales() > 0 && Score < 200) {

			Texto_FinDelJuego.setPosition(125.0f, 200.0f);
			Texto_FinDelJuego.setString("Ha Ganado!! desea mejorar el Puntaje?");

		}

		Texto_Reintentar.setString("Presiones[R] para reintentar[Esc] para salir");

	}

}


void Juego::DibujarTextos() {

	if (!FinDelJuego) {

		wnd->draw(Texto_Reloj);
		wnd->draw(Texto_Puntaje);

	}

	if (FinDelJuego) { 
		
		wnd->draw(Texto_FinDelJuego);
		wnd->draw(Texto_Reintentar);
	
	}

}

// ------------ FIN del apartado de Textos

Juego::~Juego() {

}