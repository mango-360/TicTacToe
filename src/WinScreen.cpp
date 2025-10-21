#include "WinScreen.h"
#include "World.h"

extern World world;

WinScreen::WinScreen()
{

}

WinScreen::~WinScreen()
{

}

void WinScreen::init()
{
	fstream stream;

	string tmp, background1, background2, backgroundDraw;

	stream.open(CONFIG_FOLDER + "WinScreen.txt");

	stream >> tmp >> background1;
	stream >> tmp >> background2;
	stream >> tmp >> backgroundDraw;

	stream.close();

	if (world.m_stateManager.m_game->m_board.m_winner == 1) m_background = loadTexture(background1);
	else if(world.m_stateManager.m_game->m_board.m_winner == 2) m_background = loadTexture(background2);
	else m_background = loadTexture(backgroundDraw);
}

void WinScreen::run()
{
	drawObject(m_background);
	if (InputManager::isMousePressed() || InputManager::isAnyKeyPressed())
	{
		world.m_stateManager.changeState(GAME_STATE::GAME);
	}
}

void WinScreen::destroy()
{
	SDL_DestroyTexture(m_background);
}