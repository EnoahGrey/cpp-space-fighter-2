#pragma once

#include "GameObject.h"

using namespace KatanaEngine;

/// Represents a speed boost power up for the game.

class RapidFirePowerUp : public GameObject
{
public:

    RapidFirePowerUp();

    virtual void LoadContent(ResourceManager& resourceManager);

	void m_isSpawned(Vector2 position);
    
    virtual void Update(const GameTime& gameTime);

    virtual void Draw(SpriteBatch& spriteBatch);

    virtual void PlaySound();

    virtual Vector2 GetHalfDimensions() const;

    virtual std::string ToString() const
    {
        return "Rapid Fire Power Up";
    }

    virtual CollisionType GetCollisionType() const
    {
		return (CollisionType::PowerUp | CollisionType::RapidFire);
    }

private:

    Texture* m_pTexture = nullptr;

    AudioSample* m_pPowerUpSound = nullptr;

    float m_spawnDelay = 7.0f;

    bool m_hasSpawned = false;
};