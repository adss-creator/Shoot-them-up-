#pragma once

#include "game.hpp"
#include "bullet.h"
#include "entity.h"
#include <vector>

class boss : public entity
{
public:
    boss(float x, float y, int type)
        : entity(x, y, 200, 200, 1.0f, 2), type(type)
    {
        if (type == 3)
        {
            life = 20;
            Image.w = 200;
            Image.h = 200;
            vitesse = 1.5f;
            phase = PhaseBoss::Tir;
        }
    }

    void move(float dx, float dy, float delta, std::vector<bullet>& balles)
    {
        if (life <= 0)
            return;

        if (type == 3)
        {
            moveBoss(delta, balles);
            return;
        }

        moveEnnemi(delta, balles);
    }

private:
    enum class PhaseBoss
    {
        Tir,
        CourseHaut,
        CourseBas
    };

    int type = 1;
    bool Down = true;
    bool AToucherGauche = false;

    int fireload = 0;
    float phaseTimer = 0.0f;
    float tirTimer = 0.0f;
    PhaseBoss phase = PhaseBoss::Tir;

    void moveBoss(float delta, std::vector<bullet>& balles)
    {
        phaseTimer += delta;

        switch (phase)
        {
        case PhaseBoss::Tir:
            tirTimer += delta;

            if (tirTimer >= 1.0f)
            {
                tirTimer = 0.0f;

                balles.emplace_back(
                    Image.x - 10.0f,
                    Image.y + Image.h / 2.0f,
                    false
                );
            }

            if (phaseTimer >= 5.0f)
            {
                phase = PhaseBoss::CourseHaut;
                phaseTimer = 0.0f;
                tirTimer = 0.0f;

                Image.x = 800.0f - Image.w;
                Image.y = 80.0f;
            }
            break;

        case PhaseBoss::CourseHaut:
            Image.x -= vitesse * delta * 100.0f;

            if (Image.x <= -Image.w)
            {
                phase = PhaseBoss::CourseBas;
                Image.x = 800.0f;
                Image.y = 260.0f;
            }
            break;

        case PhaseBoss::CourseBas:// Déplacement de droite à gauche en bas
            Image.x -= vitesse * delta * 100.0f;

            if (Image.x <= -Image.w)
            {
                phase = PhaseBoss::Tir;
                phaseTimer = 0.0f;
                tirTimer = 0.0f;

                Image.x = 650.0f;
                Image.y = 200.0f;
            }
            break;
        }
    }

    void moveEnnemi(float delta, std::vector<bullet>& balles)
    {
        fireload++;

        if (fireload >= 100)
        {
            fireload = 0;

            balles.emplace_back(
                Image.x - 10.0f,
                Image.y + Image.h / 2.0f,
                false
            );
        }

        Image.x += vitesse * delta * 100.0f;
    }
};