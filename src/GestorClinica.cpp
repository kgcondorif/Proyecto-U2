#include "GestorClinica.h"
#include <fstream>
#include <sstream>
#include <algorithm>

GestorClinica::GestorClinica(string archivoDatos)
    : archivoDatos(archivoDatos) {}

bool GestorClinica::cargarDatos() {
    ifstream archivo(archivoDatos);
    if (!archivo.is_open()) {
        // Si no existe aun, no es un error fatal al iniciar
        return false;
    }

    pacientes.clear();
    profesionales.clear();
    citas.clear();

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string tipo;
        getline(ss, tipo, ';');

        if (tipo == "PACIENTE") {
            string dni, nombre, tel, hc, seguro;
            getline(ss, dni, ';');
            getline(ss, nombre, ';');
            getline(ss, tel, ';');
            getline(ss, hc, ';');
            getline(ss, seguro, ';');
            pacientes.push_back(Paciente(dni, nombre, tel, hc, seguro));
        } else if (tipo == "PROFESIONAL") {
            string dni, nombre, tel, esp, tarifaStr;
            getline(ss, dni, ';');
            getline(ss, nombre, ';');
            getline(ss, tel, ';');
            getline(ss, esp, ';');
            getline(ss, tarifaStr, ';');
            double tarifa = tarifaStr.empty() ? 0.0 : stod(tarifaStr);
            profesionales.push_back(ProfesionalSalud(dni, nombre, tel, esp, tarifa));
        } else if (tipo == "CITA") {
            string cod, dniPac, espMed, fecha, hora, motivo, estado;
            getline(ss, cod, ';');
            getline(ss, dniPac, ';');
            getline(ss, espMed, ';');
            getline(ss, fecha, ';');
            getline(ss, hora, ';');
            getline(ss, motivo, ';');
            getline(ss, estado, ';');
            if (estado.empty()) estado = "Programada";
            citas.push_back(CitaMedica(cod, dniPac, espMed, fecha, hora, {motivo, estado}));
        }
    }

    archivo.close();
    return true;
}

bool GestorClinica::guardarDatos() {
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

    for (const auto& c : citas) {
        DetalleAtencion det = c.getDetalle();
        archivo << "CITA;" << c.getCodigo() << ";" << c.getDniPaciente() << ";"
                << c.getEspecialidadMedico() << ";" << c.getFecha() << ";"
                << c.getHora() << ";" << det.motivo << ";" << det.estado << "\n";
    }

    archivo.close();
    return true;
}

bool GestorClinica::generarReporte(string nombreArchivo) const {
    ofstream rep(nombreArchivo);
    if (!rep.is_open()) {
        return false;
    }

    rep << "=== REPORTE DE CLINICA - CITAS MEDICAS ===\n";
    rep << "Total pacientes: " << pacientes.size() << "\n";
    rep << "Total profesionales: " << profesionales.size() << "\n";
    rep << "Total citas: " << citas.size() << "\n\n";

    for (const auto& c : citas) {
        rep << c << "\n";
    }

    rep.close();
    return true;
}

void GestorClinica::agregarPaciente(Paciente p) {
    // Detalle simple: luego conviene evitar duplicados por DNI y avisar si ya existe
    pacientes.push_back(p);
}

void GestorClinica::agregarProfesional(ProfesionalSalud prof) {
    // Detalle simple: luego conviene validar duplicados por DNI
    profesionales.push_back(prof);
}

bool GestorClinica::agendarCita(CitaMedica cita) {
    // Verifica si ya existe una cita con el mismo codigo o mismo horario en la especialidad
    for (const auto& c : citas) {
        if (c == cita) {
            return false;
        }
    }
    citas.push_back(cita);
    return true;
}

bool GestorClinica::cancelarCita(string codigoCita) {
    for (auto& c : citas) {
        if (c.getCodigo() == codigoCita) {
            c.setEstado("Cancelada");
            return true;
        }
    }
    return false;
}

void GestorClinica::listarPacientes() const {
    if (pacientes.empty()) {
        cout << "No hay pacientes registrados.\n";
        return;
    }
    for (auto& p : pacientes) {
        const Persona* ptr = &p;
        ptr->mostrarInfo();
    }
}

void GestorClinica::listarProfesionales() const {
    if (profesionales.empty()) {
        cout << "No hay profesionales registrados.\n";
        return;
    }
    for (auto& prof : profesionales) {
        const Persona* ptr = &prof;
        ptr->mostrarInfo();
    }
}

void GestorClinica::listarCitas() const {
    if (citas.empty()) {
        cout << "No hay citas registradas.\n";
        return;
    }
    for (const auto& c : citas) {
        cout << c << "\n";
    }
}

void GestorClinica::buscarCitaPorFecha(string fecha) const {
    bool encontrada = false;
    for (const auto& c : citas) {
        if (c.getFecha() == fecha) {
            cout << c << "\n";
            encontrada = true;
        }
    }
    if (!encontrada) {
        cout << "No se encontraron citas en la fecha " << fecha << ".\n";
    }
}

void GestorClinica::ordenarCitas() {
    sort(citas.begin(), citas.end());
}
