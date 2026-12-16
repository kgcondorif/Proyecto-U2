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
        bool generarReporte(string);

        void agregarPaciente(Paciente);
        void agregarProfesional(ProfesionalSalud);
        bool agendarCita(CitaMedica);
        bool cancelarCita(string);

        void listarPacientes();
        void listarProfesionales();
        void listarCitas();
        void buscarCitaPorFecha(string);
        void buscarCitaPorDni(string);
        void buscarCitaPorEspecialidad(string);
        void ordenarCitas();
};

#endif