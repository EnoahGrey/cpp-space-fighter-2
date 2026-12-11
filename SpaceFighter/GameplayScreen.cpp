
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
	SetTransitionOutTime(2);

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

// This method is called when the level is complete and ready to advance to the next level.
void GameplayScreen::Update(const GameTime& gameTime)
{
	m_pLevel->Update(gameTime);

	// If the level is complete and ready to advance, initiate the transition to the next level.
	if (m_pLevel->IsReadyToAdvance() &&
		!m_transitionToNextLevel)
	{
		AdvanceLevel();
	}

	if (m_transitionToNextLevel)
	{
		m_transitionTimer -= gameTime.GetElapsedTime();

		if (m_transitionTimer <= 0)
		{
			m_transitionToNextLevel = false;

			const int LEVEL_COUNT = 2; //Only accounts for 2 levels so far, but can be changed to account for more levels in the future.

			m_levelIndex++;

			// If there are more levels to load, load the next level. Otherwise, exit to the main menu.
			if (m_levelIndex < LEVEL_COUNT)
			{
				LoadLevel(m_levelIndex);

				Show();
			}
			else
			{
				Exit();
			}
		}
	}
}

void GameplayScreen::Draw(SpriteBatch& spriteBatch)
{
	spriteBatch.Begin();

	m_pLevel->Draw(spriteBatch);

	spriteBatch.End();
}

void GameplayScreen::AdvanceLevel()
{
	m_transitionToNextLevel = true;

	// Sets the transition timer to 2 seconds, which is the time it takes for the screen to fade out and transition to the next level. //
	m_transitionTimer = 2.0f;
}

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
