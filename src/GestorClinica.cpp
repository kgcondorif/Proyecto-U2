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
            agregarPaciente(Paciente(c[1], c[2], c[3], c[4], c[5]));
        } else if (c[0] == "PROFESIONAL" && (int)c.size() >= 6) {
            double tarifa = 0.0;
            if (!c[5].empty()) {
                try {
                    tarifa = stod(c[5]);
                    if (tarifa < 0.0) {
                        tarifa = 0.0;
                    }
                } catch (...) {
                    tarifa = 0.0;
                }
            }
            agregarProfesional(ProfesionalSalud(c[1], c[2], c[3], c[4], tarifa));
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
    string dniNuevo = "";
    for (int i = 0; i < (int)p.getDni().size(); i++) {
        char ch = p.getDni()[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            if (ch >= 'A' && ch <= 'Z') {
                ch = ch + ('a' - 'A');
            }
            dniNuevo += ch;
        }
    }

    for (auto& existente : pacientes) {
        string dniExistente = "";
        for (int i = 0; i < (int)existente.getDni().size(); i++) {
            char ch = existente.getDni()[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + ('a' - 'A');
                }
                dniExistente += ch;
            }
        }
        if (dniExistente == dniNuevo) {
            cout << "Aviso: ya existe un paciente con el DNI " << p.getDni() << endl;
            return;
        }
    }

    pacientes.push_back(p);
}

void GestorClinica :: agregarProfesional(ProfesionalSalud prof) {
    string dniNuevo = "";
    for (int i = 0; i < (int)prof.getDni().size(); i++) {
        char ch = prof.getDni()[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            if (ch >= 'A' && ch <= 'Z') {
                ch = ch + ('a' - 'A');
            }
            dniNuevo += ch;
        }
    }

    for (auto& existente : profesionales) {
        string dniExistente = "";
        for (int i = 0; i < (int)existente.getDni().size(); i++) {
            char ch = existente.getDni()[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + ('a' - 'A');
                }
                dniExistente += ch;
            }
        }
        if (dniExistente == dniNuevo) {
            cout << "Aviso: ya existe un profesional con el DNI " << prof.getDni() << endl;
            return;
        }
    }

    profesionales.push_back(prof);
}

bool GestorClinica :: agendarCita(CitaMedica cita) {
    string dniBuscado = "";
    for (int i = 0; i < (int)cita.getDniPaciente().size(); i++) {
        char ch = cita.getDniPaciente()[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            if (ch >= 'A' && ch <= 'Z') {
                ch = ch + ('a' - 'A');
            }
            dniBuscado += ch;
        }
    }

    bool existePaciente = false;
    for (auto& p : pacientes) {
        string dniPac = "";
        for (int i = 0; i < (int)p.getDni().size(); i++) {
            char ch = p.getDni()[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + ('a' - 'A');
                }
                dniPac += ch;
            }
        }
        if (dniPac == dniBuscado) {
            existePaciente = true;
            break;
        }
    }
    if (!existePaciente) {
        return false;
    }

    string espBuscada = "";
    for (int i = 0; i < (int)cita.getEspecialidadMedico().size(); i++) {
        char ch = cita.getEspecialidadMedico()[i];
        if (ch != '\r' && ch != '\n') {
            if (ch >= 'A' && ch <= 'Z') {
                ch = ch + ('a' - 'A');
            }
            espBuscada += ch;
        }
    }
    while (!espBuscada.empty() && espBuscada.front() == ' ') {
        espBuscada.erase(espBuscada.begin());
    }
    while (!espBuscada.empty() && espBuscada.back() == ' ') {
        espBuscada.pop_back();
    }

    bool existeEspecialidad = false;
    for (auto& prof : profesionales) {
        string espProf = "";
        for (int i = 0; i < (int)prof.getEspecialidad().size(); i++) {
            char ch = prof.getEspecialidad()[i];
            if (ch != '\r' && ch != '\n') {
                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + ('a' - 'A');
                }
                espProf += ch;
            }
        }
        while (!espProf.empty() && espProf.front() == ' ') {
            espProf.erase(espProf.begin());
        }
        while (!espProf.empty() && espProf.back() == ' ') {
            espProf.pop_back();
        }
        if (espProf == espBuscada) {
            existeEspecialidad = true;
            break;
        }
    }
    if (!existeEspecialidad) {
        return false;
    }

    string codNuevo = "";
    for (int i = 0; i < (int)cita.getCodigo().size(); i++) {
        char ch = cita.getCodigo()[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            if (ch >= 'A' && ch <= 'Z') {
                ch = ch + ('a' - 'A');
            }
            codNuevo += ch;
        }
    }

    string fechaNueva = "";
    for (int i = 0; i < (int)cita.getFecha().size(); i++) {
        char ch = cita.getFecha()[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            fechaNueva += ch;
        }
    }

    string horaNueva = "";
    for (int i = 0; i < (int)cita.getHora().size(); i++) {
        char ch = cita.getHora()[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            horaNueva += ch;
        }
    }

    string estadoNueva = "";
    for (int i = 0; i < (int)cita.getDetalle().estado.size(); i++) {
        char ch = cita.getDetalle().estado[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            if (ch >= 'A' && ch <= 'Z') {
                ch = ch + ('a' - 'A');
            }
            estadoNueva += ch;
        }
    }

    for (auto& c : citas) {
        string codExistente = "";
        for (int i = 0; i < (int)c.getCodigo().size(); i++) {
            char ch = c.getCodigo()[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + ('a' - 'A');
                }
                codExistente += ch;
            }
        }
        if (codExistente == codNuevo) {
            return false;
        }

        string espExistente = "";
        for (int i = 0; i < (int)c.getEspecialidadMedico().size(); i++) {
            char ch = c.getEspecialidadMedico()[i];
            if (ch != '\r' && ch != '\n') {
                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + ('a' - 'A');
                }
                espExistente += ch;
            }
        }
        while (!espExistente.empty() && espExistente.front() == ' ') {
            espExistente.erase(espExistente.begin());
        }
        while (!espExistente.empty() && espExistente.back() == ' ') {
            espExistente.pop_back();
        }

        string fechaExistente = "";
        for (int i = 0; i < (int)c.getFecha().size(); i++) {
            char ch = c.getFecha()[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                fechaExistente += ch;
            }
        }

        string horaExistente = "";
        for (int i = 0; i < (int)c.getHora().size(); i++) {
            char ch = c.getHora()[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                horaExistente += ch;
            }
        }

        string estadoExistente = "";
        for (int i = 0; i < (int)c.getDetalle().estado.size(); i++) {
            char ch = c.getDetalle().estado[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + ('a' - 'A');
                }
                estadoExistente += ch;
            }
        }

        if (espExistente == espBuscada &&
            fechaExistente == fechaNueva &&
            horaExistente == horaNueva &&
            estadoExistente != "cancelada" &&
            estadoNueva != "cancelada") {
            return false;
        }
    }

    citas.push_back(cita);
    return true;
}

bool GestorClinica :: cancelarCita(string codigoCita) {
    string codBuscado = "";
    for (int i = 0; i < (int)codigoCita.size(); i++) {
        char ch = codigoCita[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            if (ch >= 'A' && ch <= 'Z') {
                ch = ch + ('a' - 'A');
            }
            codBuscado += ch;
        }
    }

    for (auto& c : citas) {
        string codExistente = "";
        for (int i = 0; i < (int)c.getCodigo().size(); i++) {
            char ch = c.getCodigo()[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + ('a' - 'A');
                }
                codExistente += ch;
            }
        }

        if (codExistente == codBuscado) {
            string estadoActual = "";
            for (int i = 0; i < (int)c.getDetalle().estado.size(); i++) {
                char ch = c.getDetalle().estado[i];
                if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                    if (ch >= 'A' && ch <= 'Z') {
                        ch = ch + ('a' - 'A');
                    }
                    estadoActual += ch;
                }
            }
            if (estadoActual == "cancelada") {
                cout << "La cita ya estaba cancelada." << endl;
                return true;
            }
            c.setEstado("Cancelada");
            return true;
        }
    }
    return false;
}

void GestorClinica :: listarPacientes() {
    if (pacientes.empty()) {
        cout << "No hay pacientes registrados." << endl;
        return;
    }
    for (auto& p : pacientes) {
        Persona* ptr = &p;
        ptr->mostrarInfo();
    }
}

void GestorClinica :: listarProfesionales() {
    if (profesionales.empty()) {
        cout << "No hay profesionales registrados." << endl;
        return;
    }
    for (auto& prof : profesionales) {
        Persona* ptr = &prof;
        ptr->mostrarInfo();
    }
}

void GestorClinica :: listarCitas() {
    if (citas.empty()) {
        cout << "No hay citas registradas." << endl;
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
        cout << "No se encontraron citas en la fecha " << fecha << endl;
    }
}

void GestorClinica :: buscarCitaPorDni(string dniPaciente) {
    bool encontrada = false;
    for (auto& c : citas) {
        if (c.getDniPaciente() == dniPaciente) {
            cout << c << endl;
            encontrada = true;
        }   
    }
    if (!encontrada) {
        cout << "No se encontraron citas para el paciente con DNI " << dniPaciente << endl;
    }
}

void GestorClinica :: buscarCitaPorEspecialidad(string especialidad) {
    bool encontrada = false;
    for (auto& c : citas) {
        if (c.getEspecialidadMedico() == especialidad) {
            cout << c << endl;
            encontrada = true;
        }
    }
    if (!encontrada) {
        cout << "No se encontraron citas en la especialidad " << especialidad << endl;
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