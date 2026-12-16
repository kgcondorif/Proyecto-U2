#ifndef PROFESIONAL_SALUD_H
#define PROFESIONAL_SALUD_H

#include "Persona.h"
#include <string>

using namespace std;

class ProfesionalSalud : public Persona {
private:
    string especialidad;
    double tarifa;

public:
    ProfesionalSalud();
    ProfesionalSalud(string dni, string nombre, string telefono,
                     string especialidad, double tarifa);

    string getEspecialidad() const;
    double getTarifa() const;
    void setTarifa(double nuevaTarifa);

    void mostrarInfo() const override;
};

#endif
