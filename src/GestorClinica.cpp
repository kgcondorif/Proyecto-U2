#include "GestorClinica.h"
#include <fstream>
#include <iostream>

using namespace std;

GestorClinica :: GestorClinica(string archivoDatos) {
    this->archivoDatos = archivoDatos;
}

bool GestorClinica :: cargarDatos() {
    ifstream archivo(archivoDatos);
    if (!archivo.is_open()) {
        return false;
    }

    pacientes.clear();
    profesionales.clear();
    citas.clear();

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) {
            continue;
        }

        vector<string> c;
        string parte = "";

        for (int i = 0; i < (int)linea.size(); i++) {
            if (linea[i] == ';') {
                c.push_back(parte);
                parte = "";
            } else if (linea[i] != '\r') {
                parte += linea[i];
            }
        }
        c.push_back(parte);

        if (c[0] == "PACIENTE" && (int)c.size() >= 6) {
            pacientes.push_back(Paciente(c[1], c[2], c[3], c[4], c[5]));
        } else if (c[0] == "PROFESIONAL" && (int)c.size() >= 6) {
            double tarifa = 0.0;
            if (!c[5].empty()) {
                tarifa = stod(c[5]);
            }
            profesionales.push_back(ProfesionalSalud(c[1], c[2], c[3], c[4], tarifa));
        } else if (c[0] == "CITA" && (int)c.size() >= 7) {
            string estado = "Programada";
            if ((int)c.size() >= 8 && !c[7].empty()) {
                estado = c[7];
            }
            citas.push_back(CitaMedica(c[1], c[2], c[3], c[4], c[5], {c[6], estado}));
        }
    }

    archivo.close();
    return true;
}

bool GestorClinica :: guardarDatos() {
    ofstream archivo(archivoDatos);
    if (!archivo.is_open()) {
        return false;
    }

    for (auto& p : pacientes) {
        archivo << "PACIENTE;" << p.getDni() << ";" << p.getNombre() << ";"
                << p.getTelefono() << ";" << p.getCodigoHistoria() << ";"
                << p.getSeguro() << endl;
    }

    for (auto& prof : profesionales) {
        archivo << "PROFESIONAL;" << prof.getDni() << ";" << prof.getNombre() << ";"
                << prof.getTelefono() << ";" << prof.getEspecialidad() << ";"
                << prof.getTarifa() << endl;
    }

    for (auto& c : citas) {
        DetalleAtencion det = c.getDetalle();
        archivo << "CITA;" << c.getCodigo() << ";" << c.getDniPaciente() << ";"
                << c.getEspecialidadMedico() << ";" << c.getFecha() << ";"
                << c.getHora() << ";" << det.motivo << ";" << det.estado << endl;
    }

    archivo.close();
    return true;
}

bool GestorClinica :: generarReporte(string nombreArchivo) {
    ofstream rep(nombreArchivo);
    if (!rep.is_open()) {
        return false;
    }

    rep << "=== REPORTE DE CLINICA - CITAS MEDICAS ===" << endl;
    rep << "Total pacientes: " << pacientes.size() << endl;
    rep << "Total profesionales: " << profesionales.size() << endl;
    rep << "Total citas: " << citas.size() << endl << endl;

    for (auto& c : citas) {
        rep << c << endl;
    }

    rep.close();
    return true;
}

void GestorClinica :: agregarPaciente(Paciente p) {
    pacientes.push_back(p);
}

void GestorClinica :: agregarProfesional(ProfesionalSalud prof) {
    profesionales.push_back(prof);
}

bool GestorClinica :: agendarCita(CitaMedica cita) {
    bool existePaciente = false;
    for (auto& p : pacientes) {
        if (p.getDni() == cita.getDniPaciente()) {
            existePaciente = true;
            break;
        }
    }
    if (!existePaciente) {
        return false;
    }

    bool existeEspecialidad = false;
    for (auto& prof : profesionales) {
        if (prof.getEspecialidad() == cita.getEspecialidadMedico()) {
            existeEspecialidad = true;
            break;
        }
    }
    if (!existeEspecialidad) {
        return false;
    }

    for (auto& c : citas) {
        if (c == cita) {
            return false;
        }
    }

    citas.push_back(cita);
    return true;
}

bool GestorClinica :: cancelarCita(string codigoCita) {
    for (auto& c : citas) {
        if (c.getCodigo() == codigoCita) {
            c.setEstado("Cancelada");
            return true;
        }
    }
    return false;
}

void GestorClinica :: listarPacientes() {
    if (pacientes.empty()) {
        cout << "No hay pacientes registrados.\n";
        return;
    }
    for (auto& p : pacientes) {
        Persona* ptr = &p;
        ptr->mostrarInfo();
    }
}

void GestorClinica :: listarProfesionales() {
    if (profesionales.empty()) {
        cout << "No hay profesionales registrados.\n";
        return;
    }
    for (auto& prof : profesionales) {
        Persona* ptr = &prof;
        ptr->mostrarInfo();
    }
}

void GestorClinica :: listarCitas() {
    if (citas.empty()) {
        cout << "No hay citas registradas.\n";
        return;
    }
    for (auto& c : citas) {
        cout << c << endl;
    }
}

void GestorClinica :: buscarCitaPorFecha(string fecha) {
    bool encontrada = false;
    for (auto& c : citas) {
        if (c.getFecha() == fecha) {
            cout << c << endl;
            encontrada = true;
        }
    }
    if (!encontrada) {
        cout << "No se encontraron citas en la fecha " << fecha << ".\n";
    }
}

void GestorClinica :: ordenarCitas() {
    for (int i = 0; i < (int)citas.size(); i++) {
        for (int j = i + 1; j < (int)citas.size(); j++) {
            if (citas[j] < citas[i]) {
                CitaMedica temp = citas[i];
                citas[i] = citas[j];
                citas[j] = temp;
            }
        }
    }
}