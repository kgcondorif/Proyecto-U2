# Sistema de Gestión de Citas Médicas en C++

Aplicación de consola en C++ orientada a objetos para administrar pacientes, profesionales de la salud y citas médicas, con persistencia en archivo de texto plano (`data\datos_clinica.txt`), búsquedas por fecha, DNI y especialidad, ordenamiento cronológico y exportación de reportes.

## Integrantes del equipo

* **Kael Gonzalo Condori Fora** — GitHub: `@kgcondorif`
* **Joshep Alonso Condori Vera** — GitHub: `@jacondoriv-alt`

## Enlace al informe colaborativo

* **Informe en Google Docs:** https://docs.google.com/document/d/18GjgREPwtMaToik9ODQkFiPJsM6bIjKlGIpHxPPYO64/edit?tab=t.0

## Problema abordado y solución implementada

### Problema abordado
En una clínica o consultorio, gestionar citas manualmente o mediante registros sin validación genera duplicidad de pacientes, sobrecarga de horarios más allá de la capacidad real de atención por especialidad, cruces de horario para un mismo paciente, dificultades para localizar citas por fecha, DNI o especialidad y pérdida de información al cerrar el programa.

### Solución implementada
Se desarrolló un sistema en C++ basado en programación orientada a objetos (`Persona`, `Paciente`, `ProfesionalSalud`, `CitaMedica` y `GestorClinica`) que:
* Persiste pacientes, profesionales y citas en `data\datos_clinica.txt` mediante líneas separadas por punto y coma (`;`).
* Valida DNIs normalizados para impedir registros duplicados, calcula los cupos disponibles por especialidad según el número de profesionales registrados y bloquea citas duplicadas del mismo paciente en igual fecha y hora.

## Requisitos de compilación y ejecución

* **Sistema operativo:** Windows 10 o superior.
* **Control de versiones:** `Git` para Windows instalado.
* **Compilador:** `g++` (por ejemplo, MinGW-w64 o MSYS2) con soporte para **C++17** o superior, agregado a la variable de entorno `PATH`.
* **Consola:** Símbolo del sistema (`CMD`) o `PowerShell`.
* **Estructura de directorios del proyecto:**
  ```text
  Proyecto-U2\
  ├── data\
  │   └── datos_clinica.txt
  ├── reportes\
  │   └── reporte_citas.txt
  ├── src\
  │   ├── Persona.h / Persona.cpp
  │   ├── Paciente.h / Paciente.cpp
  │   ├── ProfesionalSalud.h / ProfesionalSalud.cpp
  │   ├── CitaMedica.h / CitaMedica.cpp
  │   ├── GestorClinica.h / GestorClinica.cpp
  │   └── main.cpp
  └── README.md
  ```

## Instrucciones para clonar, compilar y ejecutar en Windows

Abre **CMD** o **PowerShell** en la carpeta donde deseas guardar el proyecto y ejecuta los siguientes comandos:

### 1. Clonar el repositorio y entrar al directorio del proyecto

```cmd
git clone https://github.com/kgcondorif/Proyecto-U2.git
cd Proyecto-U2
```

### 2. Preparar carpetas de trabajo, compilar con `g++` y ejecutar

```cmd
if not exist data mkdir data
if not exist reportes mkdir reportes
g++ -std=c++17 -Wall -Wextra src\*.cpp -o clinica.exe
clinica.exe
```

## Principales funcionalidades

* **Gestión de pacientes (`agregarPaciente`, `listarPacientes`):** Registra pacientes normalizando el DNI (eliminando espacios, tabulaciones y saltos de línea, y convirtiendo caracteres `'A'..'Z'` a `'a'..'z'`) para evitar DNIs duplicados.
* **Gestión de profesionales de la salud (`agregarProfesional`, `listarProfesionales`):** Registra profesionales con especialidad y tarifa, determinando la cantidad de cupos disponibles para cada especialidad.
* **Agendamiento con validación de cupos y choques (`agendarCita`):** Comprueba que el paciente exista, que haya al menos un profesional en la especialidad (limpiando espacios al inicio y al final y conservando espacios intermedios como en `"Medicina General"`), que no se repita el código de cita, que la cantidad de citas activas (no `"Cancelada"`) en esa especialidad, fecha y hora sea menor que el número de profesionales de esa especialidad y que el mismo paciente no tenga otra cita activa a la misma fecha y hora.
* **Cancelación y listado de citas (`cancelarCita`, `listarCitas`):** Cambia el estado de una cita a `"Cancelada"` por código y muestra los registros de pacientes, profesionales y citas.
* **Búsquedas y ordenamiento (`buscarCitaPorFecha`, `buscarCitaPorDni`, `buscarCitaPorEspecialidad`, `ordenarCitas`):** Permite consultar citas por fecha, DNI o especialidad (con tolerancia a espacios y saltos de línea) y ordenar las citas de forma cronológica.
* **Persistencia y reportes (`cargarDatos`, `guardarDatos`, `generarReporte`):** Carga y guarda los datos en `data\datos_clinica.txt` y exporta reportes de resumen a `reportes\`.

## Formato del archivo de datos (`data\datos_clinica.txt`)

```text
PACIENTE;DNI;Nombre;Telefono;CodigoHistoria;Seguro
PROFESIONAL;DNI;Nombre;Telefono;Especialidad;Tarifa
CITA;Codigo;DNI_Paciente;Especialidad;Fecha;Hora;Motivo;Estado
```

## Casos de prueba para demostrar el funcionamiento

1. **Bloqueo de DNI duplicado en pacientes:**
   * Registrar un paciente con DNI `73112244` y luego intentar registrar otro con `73112244 ` (con espacio adicional o letras en mayúscula/minúscula). El sistema debe mostrar el aviso de duplicado y no agregar el segundo registro.
2. **Cupos simultáneos según cantidad de profesionales:**
   * En una especialidad con 2 profesionales (por ejemplo, `Cardiologia` el `2026-12-20` a las `10:30` con 2 citas activas), intentar agendar una tercera cita en esa misma especialidad, fecha y hora. El sistema debe rechazarla por falta de cupos.
3. **Bloqueo de doble cita para el mismo paciente a la misma hora:**
   * Intentar agendar una nueva cita activa para un paciente que ya tiene otra cita no `"Cancelada"` en la misma fecha y hora (en la misma o distinta especialidad). El sistema debe rechazarla.
4. **Limpieza de extremos conservando espacios intermedios en especialidad:**
   * Buscar o agendar con `"  Medicina General  "`: el sistema elimina los espacios iniciales y finales pero conserva el espacio intermedio para coincidir con `"Medicina General"`.
5. **Ordenamiento cronológico y generación de reporte:**
   * Ejecutar la opción de ordenar citas, listar para verificar el orden por fecha (`YYYY-MM-DD`) y hora (`HH:MM`), y generar un reporte en `reportes\reporte_presentacion.txt`.