#include "stdafx.h"
#include "MyGame.h"
#include <sstream>

CMyGame::CMyGame(void) : 
		planet(512, 384, 50, 50, "earth.gif", 0),
		rocket(20, 28, "rocket.bmp", CColor::Blue(), 0)
{
	// TODO: add initialisation here
}

CMyGame::~CMyGame(void)
{
	// TODO: add destruction code here
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	if (IsMenuMode())
		return;

	// calculate distance between planet and rocket
	float r = Distance(rocket.GetPosition(), planet.GetPosition());

	if (r < 25)
		// crash!
		rocket.SetVelocity(0, 0);
	else
	{
		// "gravity constant" - we don't use the real value, 
		// this variable is simply use to tune up the attraction force
		const float C = 28000;

		// TODO:
		// calculate the gravitational acceleration (depends on the distance)


		// TODO:
		// acceleration vector - same direction as the planet but the size is a 


		// TODO:
		// Accelerate the rocket!


		// remove this line to get more real 'cosmic' motion!
		rocket.SetRotation(rocket.GetDirection());
	}

	planet.Update(GetTime());
	rocket.Update(GetTime());
}

void CMyGame::OnDraw(CGraphics* g)
{
	planet.Draw(g);
	rocket.Draw(g);

	*g << color(CColor::Yellow());
	*g << "Position: " << rocket.GetX() << ", " << rocket.GetY() << endl;
	*g << "Velocity: " << (int)rocket.GetVelocity().m_x << ", " << (int)rocket.GetVelocity().m_y << endl;
	if (IsMenuMode())
		*g << "Click anywhere to put your spacecraft, then drag to determine velocity vector";
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
}

// called at the start of a new game - display menu here
void CMyGame::OnDisplayMenu()
{
	rocket.SetVelocity(0, 0);
}

// called when Game Mode entered
void CMyGame::OnStartGame()
{
}

// called when Game is Over
void CMyGame::OnGameOver()
{
}

// one time termination code
void CMyGame::OnTerminate()
{
}

/////////////////////////////////////////////////////
// Keyboard Event Handlers

void CMyGame::OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode)
{
	if (sym == SDLK_F4 && (mod & (KMOD_LALT | KMOD_RALT)))
		StopGame();
	if (sym == SDLK_SPACE)
		PauseGame();
	if (sym == SDLK_F2)
		NewGame();
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
	if (IsMenuMode() && bLeft)
	{
		rocket.SetVelocity(x - rocket.GetX(), y - rocket.GetY());
		rocket.SetRotation(rocket.GetDirection());
	}
}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{
	rocket.SetPosition(x, y);
	NewGame();
}

void CMyGame::OnLButtonUp(Uint16 x,Uint16 y)
{
	if (IsMenuMode())
		StartGame();
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonUp(Uint16 x,Uint16 y)
{
}
