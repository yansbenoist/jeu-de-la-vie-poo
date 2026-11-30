#pragma once

class Etat {
public:
    virtual bool estVivante() const = 0;
    virtual ~Etat() = default;
};