#ifndef CITA_MEDICA_H
#define CITA_MEDICA_H

#include <string>
#include <iostream>

using namespace std;

struct DetalleAtencion {
    string motivo;
    string estado; // "Programada", "Atendida", "Cancelada"
};

class CitaMedica {
private:
    string codigo;
    string dniPaciente;
    string especialidadMedico;
    string fecha; // Ej: "2026-12-20"
    string hora;  // Ej: "10:00"
    DetalleAtencion detalle;

public:
    CitaMedica();
    CitaMedica(string codigo, string dniPaciente, string especialidadMedico,
               string fecha, string hora, DetalleAtencion detalle);

    string getCodigo() const;
    string getDniPaciente() const;
    string getEspecialidadMedico() const;
    string getFecha() const;
    string getHora() const;
    DetalleAtencion getDetalle() const;

    bool estaActiva() const;
    void setEstado(string nuevoEstado);
    void setFechaHora(string nuevaFecha, string nuevaHora);

    bool operator==(const CitaMedica& otra) const;
    bool operator<(const CitaMedica& otra) const;
    friend ostream& operator<<(ostream& os, const CitaMedica& c);
};

#endif
