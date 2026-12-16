#ifndef GESTOR_CLINICA_H
#define GESTOR_CLINICA_H

#include "Paciente.h"
#include "ProfesionalSalud.h"
#include "CitaMedica.h"
#include <vector>
#include <string>

using namespace std;

class GestorClinica {
private:
    vector<Paciente> pacientes;
    vector<ProfesionalSalud> profesionales;
    vector<CitaMedica> citas;
    string archivoDatos;

public:
    GestorClinica(string archivoDatos = "data/datos_iniciales.txt");

    bool cargarDatos();
    bool guardarDatos();
    bool generarReporte(string nombreArchivo) const;

    void agregarPaciente(Paciente p);
    void agregarProfesional(ProfesionalSalud prof);
    bool agendarCita(CitaMedica cita);
    bool cancelarCita(string codigoCita);

    void listarPacientes() const;
    void listarProfesionales() const;
    void listarCitas() const;
    void buscarCitaPorFecha(string fecha) const;
    void ordenarCitas();
};

#endif
