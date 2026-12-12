#include "RapidFirePowerUp.h"
#include "Level.h"

RapidFirePowerUp::RapidFirePowerUp()
{
    SetCollisionRadius(20);
}

void RapidFirePowerUp::LoadContent(ResourceManager& resourceManager)
{
    m_pTexture = resourceManager.Load<Texture>("Textures\\speedboost.png");
    m_pPowerUpSound = resourceManager.Load<AudioSample>("Audio\\Effects\\PowerUp.wav");

    m_pPowerUpSound->SetVolume(0.8f);

    SetPosition(Game::GetScreenWidth() / 2, -50);

    Deactivate();
}

void RapidFirePowerUp::m_isSpawned(Vector2 position)
{
	SetPosition(position);
	Activate();
	m_hasSpawned = true;
}

void RapidFirePowerUp::Update(const GameTime& gameTime)
{
	if (!IsActive()) return;

	TranslatePosition(Vector2(0, 200) * gameTime.GetElapsedTime());
	GetCurrentLevel()->UpdateSectorPosition(this);

	if (GetPosition().Y > Game::GetScreenHeight() + 50)
	{
		Deactivate();
	}

   // if (!m_hasSpawned)
   // {
   //     //m_spawnDelay -= gameTime.GetElapsedTime();  //timer based spawn

   //     void RapidFirePowerUp::m_isSpawned(Vector2 position)
   //     {
			//SetPosition(position);
			//Activate();
			//m_hasSpawned = true;        
   //     }

   //     if (m_spawnDelay <= 0)
   //     {
   //         Activate();
   //         m_hasSpawned = true;
   //     }

   //     return;
   // }

    // This will move the power-up down the screen. //
    TranslatePosition(
        Vector2(0, 200) * gameTime.GetElapsedTime()
    );

    GetCurrentLevel()->UpdateSectorPosition(this);

    // This brings the power up down the screen, and deactivates it once it goes off-screen. //
    if (GetPosition().Y > Game::GetScreenHeight() + 50)
    {
        Deactivate();
    }
}

void RapidFirePowerUp::Draw(SpriteBatch& spriteBatch)
{
    if (IsActive())
    {
        spriteBatch.Draw(
            m_pTexture,
            GetPosition(),
            Color::BLUEVIOLET,
            m_pTexture->GetCenter()
        );
    }
}

// This plays a sound effect for the speed boost power up. //
void RapidFirePowerUp::PlaySound()
{
    if (m_pPowerUpSound)
    {
        m_pPowerUpSound->Play();
    }
}

Vector2 RapidFirePowerUp::GetHalfDimensions() const
{
    return m_pTexture->GetCenter();
}