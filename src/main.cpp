#include "GestorClinica.h"
#include <iostream>
#include <string>
#include <limits>

using namespace std;

void Menu();

int main() {
    GestorClinica gestor("data/datos_iniciales.txt");

    if (gestor.cargarDatos()) {
        cout << "Datos cargados desde data/datos_iniciales.txt." << endl;
    } else {
        cout << "No se encontro archivo previo en data/datos_iniciales.txt; se inicia vacio." << endl;
    }

    int opcion = -1;
    do {
        Menu();
        cout << "Seleccione una opcion: ";
        if (!(cin >> opcion)) {
            cout << "Entrada invalida. Ingrese un numero entero." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcion) {
            case 1: {
                string dni, nombre, tel, hc, seguro;
                cout << "DNI: ";
                getline(cin, dni);
                cout << "Nombre completo: ";
                getline(cin, nombre);
                cout << "Telefono: ";
                getline(cin, tel);
                cout << "Codigo de historia clinica: ";
                getline(cin, hc);
                cout << "Seguro (SIS / EsSalud / Particular): ";
                getline(cin, seguro);

                gestor.agregarPaciente(Paciente(dni, nombre, tel, hc, seguro));
                cout << "Paciente registrado." << endl;
                break;
            }
            case 2: {
                string dni, nombre, tel, esp;
                double tarifa = -1.0;

                cout << "DNI: ";
                getline(cin, dni);
                cout << "Nombre completo: ";
                getline(cin, nombre);
                cout << "Telefono: ";
                getline(cin, tel);
                cout << "Especialidad: ";
                getline(cin, esp);

                while (true) {
                    cout << "Tarifa: ";
                    if (cin >> tarifa && tarifa >= 0.0) {
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        break;
                    }
                    cout << "Entrada invalida. Ingrese un monto valido (>= 0)." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                gestor.agregarProfesional(ProfesionalSalud(dni, nombre, tel, esp, tarifa));
                cout << "Profesional registrado." << endl;
                break;
            }
            case 3: {
                string cod, dniPac, espMed, fecha, hora, motivo;
                cout << "Codigo de cita: ";
                getline(cin, cod);
                cout << "DNI del paciente: ";
                getline(cin, dniPac);
                cout << "Especialidad medica: ";
                getline(cin, espMed);
                cout << "Fecha (YYYY-MM-DD): ";
                getline(cin, fecha);
                cout << "Hora (HH:MM): ";
                getline(cin, hora);
                cout << "Motivo de consulta: ";
                getline(cin, motivo);

                CitaMedica nueva(cod, dniPac, espMed, fecha, hora, {motivo, "Programada"});
                if (gestor.agendarCita(nueva)) {
                    cout << "Cita agendada correctamente." << endl;
                } else {
                    cout << "No se pudo agendar: codigo duplicado o cruce de horario en la especialidad." << endl;
                }
                break;
            }
            case 4: {
                string cod;
                cout << "Codigo de la cita a cancelar: ";
                getline(cin, cod);
                if (gestor.cancelarCita(cod)) {
                    cout << "Cita marcada como Cancelada." << endl;
                } else {
                    cout << "No se encontro ninguna cita con ese codigo." << endl;
                }
                break;
            }
            case 5: {
                gestor.listarPacientes();
                break;
            }
            case 6: {
                gestor.listarProfesionales();
                break;
            }
            case 7: {
                gestor.listarCitas();
                break;
            }
            case 8: {
                string fecha;
                cout << "Fecha a buscar (YYYY-MM-DD): ";
                getline(cin, fecha);
                gestor.buscarCitaPorFecha(fecha);
                break;
            }
            case 9: {
                string dni;
                cout << "DNI del paciente a buscar: ";
                getline(cin, dni);
                gestor.buscarCitaPorDni(dni);
                break;
            }
            case 10: {
                string esp;
                cout << "Especialidad medica a buscar: ";
                getline(cin, esp);
                gestor.buscarCitaPorEspecialidad(esp);
                break;
            }
            case 11: {
                gestor.ordenarCitas();
                cout << "Citas ordenadas cronologicamente." << endl;
                break;
            }
            case 12: {
                if (gestor.cargarDatos()) {
                    cout << "Datos recargados desde archivo." << endl;
                } else {
                    cout << "Error al abrir el archivo de datos." << endl;
                }
                break;
            }
            case 13: {
                if (gestor.guardarDatos()) {
                    cout << "Datos guardados correctamente." << endl;
                } else {
                    cout << "Error al guardar datos (verifique que exista la carpeta data/)." << endl;
                }
                break;
            }
            case 14: {
                string ruta;
                cout << "Ruta del reporte (ej. reportes/reporte_ejemplo.txt): ";
                getline(cin, ruta);
                if (ruta.empty()) {
                    ruta = "reportes/reporte_ejemplo.txt";
                }
                if (gestor.generarReporte(ruta)) {
                    cout << "Reporte generado en " << ruta << "." << endl;
                } else {
                    cout << "Error al generar reporte (verifique que exista la carpeta reportes/)." << endl;
                }
                break;
            }
            case 15: {
                char resp;
                cout << "Desea guardar los cambios antes de salir? (s/n): ";
                cin >> resp;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (resp == 's' || resp == 'S') {
                    if (gestor.guardarDatos()) {
                        cout << "Cambios guardados." << endl;
                    } else {
                        cout << "No se pudieron guardar los cambios." << endl;
                    }
                }
                cout << "Saliendo del sistema..." << endl;
                break;
            }
            default: {
                cout << "Opcion no valida. Intente de nuevo." << endl;
                break;
            }
        }
    } while (opcion != 15);

    return 0;
}

void Menu() {
    cout << endl << "========================================" << endl;
    cout << "   SISTEMA DE GESTION DE CITAS MEDICAS" << endl;
    cout << "========================================" << endl;
    cout << "1. Registrar paciente" << endl;
    cout << "2. Registrar profesional de salud" << endl;
    cout << "3. Agendar cita medica" << endl;
    cout << "4. Cancelar cita medica" << endl;
    cout << "5. Listar pacientes" << endl;
    cout << "6. Listar profesionales" << endl;
    cout << "7. Listar citas" << endl;
    cout << "8. Buscar citas por fecha (YYYY-MM-DD)" << endl;
    cout << "9. Buscar citas por DNI de paciente" << endl;
    cout << "10. Buscar citas por especialidad medica" << endl;
    cout << "11. Ordenar citas por fecha y hora" << endl;
    cout << "12. Cargar datos desde archivo" << endl;
    cout << "13. Guardar datos en archivo" << endl;
    cout << "14. Generar reporte de citas" << endl;
    cout << "15. Salir" << endl;
    cout << "----------------------------------------" << endl;
}