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
    _frameDuration(0.1f),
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
    if (!_playerTexture.loadFromFile("client/assets/player_sprite_sheet.png")) {
        std::cerr << "Failed with relative path" << std::endl;
    }
    sf::Vector2u texSize = _playerTexture.getSize();
    std::cout << "Texture dimensions: " << texSize.x << "x" << texSize.y << std::endl;
    _spriteWidth = texSize.x / 4;
    _spriteHeight = texSize.y / 5;
    _frameCount = 4;
    std::cout << "Sprite dimensions: " << _spriteWidth << "x" << _spriteHeight << std::endl;
    _playerSprite.setTexture(_playerTexture);
    _playerSprite.setTextureRect(sf::IntRect(0, 0, _spriteWidth, _spriteHeight));
    _playerSprite.setOrigin(_spriteWidth / 2.0f, _spriteHeight / 2.0f);
    _initialized = true;
    float scaleFactor = 0.3f;
    _playerSprite.setScale(scaleFactor, scaleFactor);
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
    if (!_initialized) return;
    sf::Vector2u texSize = _playerTexture.getSize();
    if (texSize.x == 0 || texSize.y == 0) return;
    int rowIndex = 0;
    switch (_playerDirection) {
        case WALK_LEFT:         rowIndex = 0; break;
        case JETPACK:           rowIndex = 1; break;
        case IDLE:              rowIndex = 2; break;
        case ELECTIC_SHOCK:     rowIndex = 3; break;
        case ON_FIRE:           rowIndex = 4; break;
        default:                rowIndex = 0; break;
    }
    if (rowIndex >= 5) rowIndex = 0;
    if (_currentFrame >= _frameCount) _currentFrame = 0;
    int x = _currentFrame * _spriteWidth;
    int y = rowIndex * _spriteHeight;
    if (x + _spriteWidth > static_cast<int>(texSize.x)) x = 0;
    if (y + _spriteHeight > static_cast<int>(texSize.y)) y = 0;
    if (_currentFrame == 0 && rowIndex == 0) {
        std::cout << "Texture rect: x=" << x << ", y=" << y
                  << ", w=" << _spriteWidth << ", h=" << _spriteHeight << std::endl;
    }
    _playerSprite.setTextureRect(sf::IntRect(x, y, _spriteWidth, _spriteHeight));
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
    if (_initialized) {
        window.draw(_playerSprite);
    }
}
