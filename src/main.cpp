#include "GestorClinica.h"
#include <iostream>
#include <limits>

using namespace std;

void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    GestorClinica gestor("data/datos_iniciales.txt");
    if (gestor.cargarDatos()) {
        cout << "Datos cargados desde data/datos_iniciales.txt\n";
    } else {
        cout << "No se encontro archivo previo. Se iniciara vacio.\n";
    }

    int opcion = 0;
    do {
        cout << "\n=== SISTEMA DE GESTION DE CITAS MEDICAS ===\n";
        cout << "1. Registrar paciente\n";
        cout << "2. Registrar profesional de salud\n";
        cout << "3. Agendar cita medica\n";
        cout << "4. Listar pacientes\n";
        cout << "5. Listar profesionales\n";
        cout << "6. Listar citas\n";
        cout << "7. Buscar citas por fecha\n";
        cout << "8. Ordenar citas por fecha y hora\n";
        cout << "9. Cancelar cita\n";
        cout << "10. Guardar datos\n";
        cout << "11. Generar reporte\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";

        if (!(cin >> opcion)) {
            limpiarBuffer();
            continue;
        }
        limpiarBuffer();

        if (opcion == 1) {
            string dni, nombre, tel, hc, seguro;
            cout << "DNI: "; getline(cin, dni);
            cout << "Nombre: "; getline(cin, nombre);
            cout << "Telefono: "; getline(cin, tel);
            cout << "Codigo Historia Clinica: "; getline(cin, hc);
            cout << "Seguro: "; getline(cin, seguro);
            gestor.agregarPaciente(Paciente(dni, nombre, tel, hc, seguro));
            cout << "Paciente registrado.\n";
        } else if (opcion == 2) {
            string dni, nombre, tel, esp;
            double tarifa;
            cout << "DNI: "; getline(cin, dni);
            cout << "Nombre: "; getline(cin, nombre);
            cout << "Telefono: "; getline(cin, tel);
            cout << "Especialidad: "; getline(cin, esp);
            cout << "Tarifa: "; cin >> tarifa;
            limpiarBuffer();
            gestor.agregarProfesional(ProfesionalSalud(dni, nombre, tel, esp, tarifa));
            cout << "Profesional registrado.\n";
        } else if (opcion == 3) {
            string cod, dniPac, esp, fecha, hora, motivo;
            cout << "Codigo cita: "; getline(cin, cod);
            cout << "DNI paciente: "; getline(cin, dniPac);
            cout << "Especialidad medico: "; getline(cin, esp);
            cout << "Fecha (YYYY-MM-DD): "; getline(cin, fecha);
            cout << "Hora (HH:MM): "; getline(cin, hora);
            cout << "Motivo: "; getline(cin, motivo);
            if (gestor.agendarCita(CitaMedica(cod, dniPac, esp, fecha, hora, {motivo, "Programada"}))) {
                cout << "Cita agendada.\n";
            } else {
                cout << "No se pudo agendar (codigo o horario ocupado).\n";
            }
        } else if (opcion == 4) {
            gestor.listarPacientes();
        } else if (opcion == 5) {
            gestor.listarProfesionales();
        } else if (opcion == 6) {
            gestor.listarCitas();
        } else if (opcion == 7) {
            string fecha;
            cout << "Fecha (YYYY-MM-DD): "; getline(cin, fecha);
            gestor.buscarCitaPorFecha(fecha);
        } else if (opcion == 8) {
            gestor.ordenarCitas();
            cout << "Citas ordenadas.\n";
            gestor.listarCitas();
        } else if (opcion == 9) {
            string cod;
            cout << "Codigo cita a cancelar: "; getline(cin, cod);
            if (gestor.cancelarCita(cod)) {
                cout << "Cita cancelada.\n";
            } else {
                cout << "Cita no encontrada.\n";
            }
        } else if (opcion == 10) {
            if (gestor.guardarDatos()) cout << "Datos guardados.\n";
        } else if (opcion == 11) {
            if (gestor.generarReporte("reportes/reporte_ejemplo.txt")) cout << "Reporte generado.\n";
        } else if (opcion == 0) {
            gestor.guardarDatos();
            cout << "Saliendo...\n";
        }
    } while (opcion != 0);

    return 0;
}
