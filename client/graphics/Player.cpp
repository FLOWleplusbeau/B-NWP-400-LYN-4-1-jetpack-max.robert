/*
** EPITECH PROJECT, 2025
** Jetpack
** File description:
** Player
*/

#include "Player.hpp"
#include <iostream>

Player::Player(int id) :
    _id(id),
    _playerDirection(WALK_LEFT),
    _lastDirection(WALK_LEFT),
    _initialized(false),
    _jetpackActive(false),
    _animationTimer(0),
    _currentFrame(0),
    _frameCount(4),
    _frameDuration(0.025f),
    _effectTimer(0),
    _effectDuration(0),
    _gravity(400.0f),
    _jetpackForce(-600.0f),
    _spriteWidth(126),
    _spriteHeight(126)
{
    init();
    _position.x = 200;
}

Player::~Player() = default;

void Player::init()
{
    if (!_playerTexture.loadFromFile(SPSHEET_PATH)) {
        std::cerr << "Failed to load player spritesheet from: " << SPSHEET_PATH << std::endl;
        return;
    }
    _playerSprite.setTexture(_playerTexture);
    _playerSprite.setTextureRect(sf::IntRect(0, 0, _spriteWidth, _spriteHeight));
    _playerSprite.setOrigin(_spriteWidth / 2.0f, _spriteHeight / 2.0f);
    _initialized = true;
    float scaleFactor = 0.5f;
    _playerSprite.setScale(scaleFactor, scaleFactor);
    setDirection(WALK_LEFT);
}

void Player::update(float deltaTime)
{
    if (!_initialized)
        return;
    if (_effectTimer > 0) {
        _effectTimer -= deltaTime;
        if (_effectTimer <= 0) {
            if (_jetpackActive)
                setDirection(JETPACK);
            else
                setDirection(WALK_LEFT);
        }
    }
    applyGravity(deltaTime);
    _position.y += _velocity.y * deltaTime;
    _playerSprite.setPosition(_position);
    updateAnimation(deltaTime);
}

void Player::applyGravity(float deltaTime)
{
    if (_jetpackActive) {
        _velocity.y = _jetpackForce;
    } else {
        _velocity.y += _gravity * deltaTime;
    }
    if (_velocity.y > 800.0f)
        _velocity.y = 800.0f;
}

void Player::updateAnimation(float deltaTime)
{
    if (_effectTimer > 0 &&
        (_playerDirection == ELECTIC_SHOCK || _playerDirection == ON_FIRE)) {
    } else if (_velocity.y < 0 && _playerDirection != JETPACK) {
        setDirection(JETPACK);
    } else if (_velocity.y >= 0 && _playerDirection == JETPACK) {
        setDirection(WALK_LEFT);
    }
    _animationTimer += deltaTime;
    if (_animationTimer >= _frameDuration) {
        _animationTimer = 0;
        _currentFrame = (_currentFrame + 1) % _frameCount;
        updateSprite();
    }
}

void Player::updateSprite()
{
    int rowIndex = 0;

    switch (_playerDirection) {
        case WALK_LEFT:         rowIndex = 0; break;
        case JETPACK:           rowIndex = 1; break;
        case IDLE:              rowIndex = 2; break;
        case ELECTIC_SHOCK:     rowIndex = 3; break;
        case ON_FIRE:           rowIndex = 4; break;
    }
    _playerSprite.setTextureRect(sf::IntRect(_currentFrame * _spriteWidth,
        rowIndex * _spriteHeight, _spriteWidth, _spriteHeight));
}

void Player::setPosition(float x, float y)
{
    _position.y = y;
    _playerSprite.setPosition(_position);
}

void Player::setDirection(Animation dir)
{
    if (_playerDirection != dir) {
        _playerDirection = dir;
        _currentFrame = 0;
        _animationTimer = 0;
        updateSprite();
    }
}

void Player::setVelocity(float vx, float vy)
{
    _velocity.x = vx;
    _velocity.y = vy;
    if (vy < 0 && !_jetpackActive) {
        activateJetpack(true);
    } else if (vy >= 0 && _jetpackActive) {
        activateJetpack(false);
    }
}

void Player::activateJetpack(bool active)
{
    _jetpackActive = active;
    if (_effectTimer <= 0) {
        if (active) {
            setDirection(JETPACK);
        } else {
            setDirection(WALK_LEFT);
        }
    }
}

void Player::hitObstacle(Animation obstacleEffect, float duration)
{
    _effectTimer = duration;
    _effectDuration = duration;
    setDirection(obstacleEffect);
    _velocity.y = -200.0f;
}

bool Player::isUsingJetpack() const
{
    return _jetpackActive;
}

sf::Vector2f Player::getPosition() const
{
    return _position;
}

Animation Player::getDirection() const
{
    return _playerDirection;
}

sf::FloatRect Player::getBounds() const
{
    return _playerSprite.getGlobalBounds();
}

void Player::draw(sf::RenderWindow& window)
{
    if (_initialized)
        window.draw(_playerSprite);
}
