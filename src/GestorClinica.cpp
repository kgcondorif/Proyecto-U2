#include "GestorClinica.h"
#include <fstream>

GestorClinica :: GestorClinica(string archivoDatos)
    : archivoDatos(archivoDatos) {}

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
        if (linea.empty()) continue;

        vector<string> c;
        string actual;
        for (size_t i = 0; i < linea.size(); ++i) {
            if (linea[i] == ';') {
                c.push_back(actual);
                actual.clear();
            } else {
                actual += linea[i];
            }
        }
        c.push_back(actual);

        if (c[0] == "PACIENTE" && c.size() >= 6) {
            pacientes.push_back(Paciente(c[1], c[2], c[3], c[4], c[5]));
        } else if (c[0] == "PROFESIONAL" && c.size() >= 6) {
            double tarifa = 0.0;
            if (!c[5].empty()) {
                try {
                    tarifa = stod(c[5]);
                } catch (...) {
                    tarifa = 0.0;
                }
            }
            profesionales.push_back(ProfesionalSalud(c[1], c[2], c[3], c[4], tarifa));
        } else if (c[0] == "CITA" && c.size() >= 7) {
            string estado = (c.size() >= 8 && !c[7].empty()) ? c[7] : "Programada";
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
                << p.getSeguro() << "\n";
    }

    for (auto& prof : profesionales) {
        archivo << "PROFESIONAL;" << prof.getDni() << ";" << prof.getNombre() << ";"
                << prof.getTelefono() << ";" << prof.getEspecialidad() << ";"
                << prof.getTarifa() << "\n";
    }

    for (auto& cita : citas) {
        DetalleAtencion det = cita.getDetalle();
        archivo << "CITA;" << cita.getCodigo() << ";" << cita.getDniPaciente() << ";"
                << cita.getEspecialidadMedico() << ";" << cita.getFecha() << ";"
                << cita.getHora() << ";" << det.motivo << ";" << det.estado << "\n";
    }

    archivo.close();
    return true;
}

bool GestorClinica :: generarReporte(string nombreArchivo) {
    ofstream rep(nombreArchivo);
    if (!rep.is_open()) {
        return false;
    }

    rep << "=== REPORTE DE CLINICA - CITAS MEDICAS ===\n";
    rep << "Total pacientes: " << pacientes.size() << "\n";
    rep << "Total profesionales: " << profesionales.size() << "\n";
    rep << "Total citas: " << citas.size() << "\n\n";

    for (auto& cita : citas) {
        rep << cita << "\n";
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
    for (auto& existente : citas) {
        if (existente == cita) {
            return false;
        }
    }
    citas.push_back(cita);
    return true;
}

bool GestorClinica :: cancelarCita(string codigoCita) {
    for (auto& cita : citas) {
        if (cita.getCodigo() == codigoCita) {
            cita.setEstado("Cancelada");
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
    for (auto& cita : citas) {
        cout << cita << "\n";
    }
}

void GestorClinica :: buscarCitaPorFecha(string fecha) {
    bool encontrada = false;
    for (auto& cita : citas) {
        if (cita.getFecha() == fecha) {
            cout << cita << "\n";
            encontrada = true;
        }
    }
    if (!encontrada) {
        cout << "No se encontraron citas en la fecha " << fecha << ".\n";
    }
}

void GestorClinica :: ordenarCitas() {
    for (size_t i = 0; i < citas.size(); ++i) {
        for (size_t j = i + 1; j < citas.size(); ++j) {
            if (citas[j] < citas[i]) {
                CitaMedica temp = citas[i];
                citas[i] = citas[j];
                citas[j] = temp;
            }
        }
    }
}