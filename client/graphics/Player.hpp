/*
** EPITECH PROJECT, 2025
** Jetpack
** File description:
** Player
*/

#ifndef GRAPHICS_PLAYER_HPP_
    #define GRAPHICS_PLAYER_HPP_
    #include <SFML/Graphics.hpp>
    #include <string>
    #define SPSHEET_PATH "client/assets/player_sprite_sheet.png"

enum Animation {
    WALK_LEFT,  // Running animation (default movement)
    JETPACK,    // When jetpack is active
    ELECTIC_SHOCK,  // When hitting electricity
    ON_FIRE,    // When hitting fire obstacles
    IDLE        // Standing still (rarely used in Jetpack Joyride)
};

class Player {
    public:
        Player(int id = 0);
        ~Player();
        void init();
        void update(float deltaTime);
        void setPosition(float x, float y);
        void setDirection(Animation dir);
        void setVelocity(float vx, float vy);
        void activateJetpack(bool active);
        void hitObstacle(Animation obstacleEffect, float duration = 1.0f);
        bool isUsingJetpack() const;
        sf::Vector2f getPosition() const;
        Animation getDirection() const;
        sf::FloatRect getBounds() const;
        void draw(sf::RenderWindow& window);

    private:
        void updateAnimation(float deltaTime);
        void updateSprite();
        void applyGravity(float deltaTime);

    private:
        int         _id;
        Animation   _playerDirection;
        Animation   _lastDirection;
        sf::Texture _playerTexture;
        sf::Sprite  _playerSprite;
        bool        _initialized;
        bool        _jetpackActive;
        // Animation
        float       _animationTimer;
        int         _currentFrame;
        int         _frameCount;
        float       _frameDuration;
        // Effect timers
        float       _effectTimer;
        float       _effectDuration;
        // Physics
        sf::Vector2f _velocity;
        sf::Vector2f _position;
        float       _gravity;
        float       _jetpackForce;
        // Sprite sheet data
        int         _spriteWidth;
        int         _spriteHeight;
};

#endif /* !GRAPHICS_PLAYER_HPP_ */
