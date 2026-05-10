#pragma once

class AnimationController
{
public:
    void Play();
    void Pause();
    void Reset();
    void SetSpeed(float speed);

    bool IsPlaying() const;
    float GetSpeed() const;
    void Update(float deltaTime);
    bool Tick();

private:
    bool  m_playing = false;
    float m_speed = 1.0f;
    float m_timer = 0.0f;
};