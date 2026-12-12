
#pragma once

#include "GameObject.h"

using namespace KatanaEngine;

/// Represents a speed boost power up for the game.

class PowerUp : public GameObject
{
public:

    PowerUp();

    virtual void LoadContent(ResourceManager& resourceManager);

    virtual void Update(const GameTime& gameTime);

    virtual void Draw(SpriteBatch& spriteBatch);

    virtual void PlaySound();

    virtual Vector2 GetHalfDimensions() const;

    virtual std::string ToString() const
    {
        return "Power Up";
    }

    virtual CollisionType GetCollisionType() const
    {
        return CollisionType::PowerUp;
    }


private:

    Texture* m_pTexture = nullptr;

    AudioSample* m_pPowerUpSound = nullptr;

    float m_spawnDelay = 7.0f;

    bool m_hasSpawned = false;
};
