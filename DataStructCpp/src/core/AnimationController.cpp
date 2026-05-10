#include "AnimationController.h"

void AnimationController::Play()
{
	m_playing = true;
}

void AnimationController::Pause()
{
	m_playing = false;
}

void AnimationController::Reset()
{
	m_playing = false;
	m_timer = 0.0f;
}

void AnimationController::SetSpeed(float speed)
{
	m_speed = speed;
}

float AnimationController::GetSpeed() const
{
	return m_speed;
}

bool AnimationController::IsPlaying() const
{
	return m_playing;
}

void AnimationController::Update(float deltaTime)
{
	if (!m_playing)
		return;
	m_timer += deltaTime * m_speed;
}

bool AnimationController::Tick()
{
	const float interval = 0.05f;

	if (m_timer >= interval)
	{
		m_timer -= interval;
		return true;
	}
	return false;
}