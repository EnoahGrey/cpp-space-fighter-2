
#pragma once

#include "KatanaEngine.h"

using namespace KatanaEngine;

class Level;

/** @brief The gameplay screen for the Space Fighter Game.
	It is responsible for creating and loading levels.
	@see Level
	@see Screen
*/
class GameplayScreen : public Screen
{

public:

	/** @brief Instantiate a gameplay screen object.
		@param levelIndex The index of the level to load. */
	GameplayScreen(const int levelIndex = 0);
	virtual ~GameplayScreen() { }

	/** @brief Load the content for the screen.
		@param resourceManager A reference to the game's resource manager. */
	virtual void LoadContent(ResourceManager& resourceManager);

	/** @brief Handle input for the screen.
		@param input The current state of all player input devices. */
	virtual void HandleInput(const InputState& input);

	/** @brief Update the screen.
		@param gameTime A reference to the game time object. */
	virtual void Update(const GameTime& gameTime);

	/** @brief Render the screen.
		@param spriteBatch A reference to the game's sprite batch, used for rendering. */
	virtual void Draw(SpriteBatch& spriteBatch);

	/** @brief Load a specific level.
		@param levelIndex The index of the level to load. */
	virtual void LoadLevel(const int levelIndex);

	// Advances to the next level. If there are no more levels, it will return to the main menu. //
	virtual void AdvanceLevel();
	
	//gameplay screens should be able to pause the game, so this returns true.
	bool CanPause() const override{ return true; }

	#pragma region ScoreLineCode
		//scoretracker for points accumulated durring play
		//virtual int ScoreLine(int score); //using this to display score on screen.
		virtual void AddPoints(int points) { m_score += points; }; //using this to add points to score when enemies are destroyed.
	#pragma endregion
	
private:

	#pragma region ScoreLineCode
		int m_score = 0;
		KatanaEngine::Font* m_pScoreFont = nullptr;
	#pragma endregion

	int m_levelIndex = 0;

	bool m_transitionToNextLevel = false;

	float m_transitionTimer = 0.0f;

	Level *m_pLevel = nullptr;

	ResourceManager *m_pResourceManager = nullptr;

};
