#include "lamp.h"

Lamp::Lamp(const glm::vec4& color)
{
    this->color = color;
}

void Lamp::SetColor(const glm::vec4& color)
{
    this->color = color;
}

const glm::vec4& Lamp::Color()
{
    return color;
}