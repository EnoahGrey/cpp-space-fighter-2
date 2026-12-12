
#include "BioEnemyArmored.h"
#include "Level.h"


// This enemy will be slower, and require 2 hits to destroy.

BioEnemyArmored::BioEnemyArmored()
{
	SetSpeed(75);
	SetMaxHitPoints(2);
	SetCollisionRadius(25);

	// Set the point value for the BioEnemyShip to 30 points.
	m_pointValue = 30;
}


void BioEnemyArmored::Update(const GameTime& gameTime)
{
	if (IsActive())
	{
		float x = sin(gameTime.GetTotalTime() * Math::PI + GetIndex());
		x *= GetSpeed() * gameTime.GetElapsedTime() * 1.1f;
		TranslatePosition(x, GetSpeed() * gameTime.GetElapsedTime());

		if (!IsOnScreen()) Deactivate();
	}

	EnemyShip::Update(gameTime);
}


void BioEnemyArmored::Draw(SpriteBatch& spriteBatch)
{
	if (IsActive())
	{
		const float alpha = GetCurrentLevel()->GetAlpha();
		spriteBatch.Draw(m_pTexture, GetPosition(), m_color * alpha, m_pTexture->GetCenter(), Vector2::ONE, Math::PI, 1);
	}
}


// Turns the armored enemy red to indicate it's been damaged. If shot again, it'll be destroyed.
void BioEnemyArmored::Hit(const float damage)
{
	EnemyShip::Hit(damage);

	if (GetHitPoints() == 1)
	{
		m_color = Color::RED;
	}

	if (!IsActive())
	{
		GetCurrentLevel()->TrySpawnPowerUp(GetPosition());
	}
}