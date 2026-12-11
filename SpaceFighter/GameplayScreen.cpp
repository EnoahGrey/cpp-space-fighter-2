
#include "GameplayScreen.h"
#include "MainMenuScreen.h"
#include "Level.h"
#include "Level01.h"
#include "Level02.h"
#include <string>

GameplayScreen::GameplayScreen(const int levelIndex)
	: m_levelIndex(levelIndex)
{
	SetTransitionInTime(1);
	SetTransitionOutTime(3);

	SetOnRemove([this]() { AddScreen(new MainMenuScreen()); });

	Show();
}

void GameplayScreen::LoadContent(ResourceManager& resourceManager)
{
	m_pResourceManager = &resourceManager;

#pragma region ScoreLionCode
	// Reset the score when loading content for a new Game.
	m_score = 0;
	// Load the font for displaying the score on screen.
	m_pScoreFont = resourceManager.Load<Font>("Fonts\\Arialbd.ttf");
#pragma endregion
	
	LoadLevel(m_levelIndex);
}

void GameplayScreen::LoadLevel(const int levelIndex)
{
	if (m_pLevel) delete m_pLevel;

	switch (levelIndex)
	{
	case 0: m_pLevel = new Level01(); break;

	case 1: m_pLevel = new Level02(); break;
	}

	m_pLevel->SetGameplayScreen(this);
	m_pLevel->LoadContent(*m_pResourceManager);
}

void GameplayScreen::HandleInput(const InputState& input)
{
	m_pLevel->HandleInput(input);
}

void GameplayScreen::Update(const GameTime& gameTime)
{
	m_pLevel->Update(gameTime);
}

void GameplayScreen::Draw(SpriteBatch& spriteBatch)
{
	spriteBatch.Begin();

	m_pLevel->Draw(spriteBatch);

	spriteBatch.End();

	spriteBatch.Begin(SpriteSortMode::Deferred, BlendState::Additive);

	#pragma region ScoreLineCode
		//variables for getting the score to display on the screen, top right.
		float x = Game::GetScreenWidth() - 20;
		float y = 20;
		Game::GetScreenWidth();
		// Draw the score on the screen.
		std::string scoreText = "SCORE: " + std::to_string(int(m_score));
		if (m_pScoreFont != nullptr)
		{
			spriteBatch.DrawString(m_pScoreFont, &scoreText, Vector2( x , y ), Color::WHITE, TextAlign::Right); //needed the & for a pointer to the string, otherwise it was giving an error.
		}
	#pragma endregion
	
	spriteBatch.End();
}