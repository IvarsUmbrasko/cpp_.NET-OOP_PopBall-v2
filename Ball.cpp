#include "Ball.h"
#include <math.h>
#include <cstdlib>

using namespace System;
using namespace System::Drawing;

Ball* ball;

void Ball::draw(Graphics^ graphics) {
	SolidBrush brush(Color::FromArgb(_color));
	Pen pen(Color::FromArgb(_borderColor), 4);
	graphics->FillEllipse(% brush, (int)(_x - _size / 2), (int)(_y - _size / 2), _size, _size);
	graphics->DrawEllipse(% pen, (int)(_x - _size / 2), (int)(_y - _size / 2), _size, _size);
}

void Ball::setPos(int x, int y) {
	if (_size / 2 > x) x = _size / 2;
	if (x > _frameWidth - _size / 2) x = _frameWidth - _size / 2;
	if (_size / 2 > y) y = _size / 2;
	if (y > _frameHeight - _size / 2) y = _frameHeight - _size / 2;

	_x = x;
	_y = y;
}

Ball::Ball(int frameWidth, int frameHeight) {
	_x = frameWidth / 2;
	_y = frameHeight / 2;
	_size = 40;
	_color = Color::FromArgb(0, 255, 0).ToArgb();
	_borderColor = Color::FromArgb(255, 0, 0).ToArgb();
	_frameWidth = frameWidth;
	_frameHeight = frameHeight;
	do {
		_dX = (rand() % 21) - 10;
		_dY = (rand() % 21) - 10;
	} while (_dX == 0 && _dY == 0);
}

void Ball::setColor(int color, int borderColor) {
	_color = color;
	_borderColor = borderColor;
}

int Ball::getSize() {
	return _size;
}

void Ball::setSize(int size) {
	if (size > 30) {
		_size = size;
	}
	else {
		_size = 30;
	}
	setPos(_x, _y);
}

float Ball::getdX() {
	return _dX;
}

float Ball::getdY() {
	return _dY;
}

void Ball::setSpeed(float dX, float dY) {
	float speed = sqrt(dX * dX + dY * dY);
	float angle = atan2(dY, dX);

	if (speed < 50 && speed > 1) {
		_dX = speed * cos(angle);
		_dY = speed * sin(angle);
	}
	if (fabs(speed) < 1) { speed = 0; angle = 0; _dX = 0; _dY = 0; }
}

void Ball::move() {
	_x += getdX();
	_y += getdY();

	if (_x - _size / 2 < 0 || _x + _size / 2 > _frameWidth) {
		_dX = -_dX;
		_x += _dX;
	}
	if (_y - _size / 2 < 0 || _y + _size / 2 > _frameHeight) {
		_dY = -_dY;
		_y += _dY;
	}
}

void Ball::followTo(int x, int y) {
	float dX = x - _x;
	float dY = y - _y;
	float angle = atan2(dY, dX);
	float speed = sqrt(_dX * _dX + _dY * _dY);
	_dX = speed * cos(angle);
	_dY = speed * sin(angle);
}