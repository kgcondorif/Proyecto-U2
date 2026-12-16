#include "CitaMedica.h"

CitaMedica::CitaMedica()
    : codigo(""), dniPaciente(""), especialidadMedico(""), fecha(""), hora(""),
      detalle{"", "Programada"} {}

CitaMedica::CitaMedica(string codigo, string dniPaciente, string especialidadMedico,
                       string fecha, string hora, DetalleAtencion detalle)
    : codigo(codigo), dniPaciente(dniPaciente), especialidadMedico(especialidadMedico),
      fecha(fecha), hora(hora), detalle(detalle) {}

string CitaMedica::getCodigo() const {
    return codigo;
}

string CitaMedica::getDniPaciente() const {
    return dniPaciente;
}

string CitaMedica::getEspecialidadMedico() const {
    return especialidadMedico;
}

string CitaMedica::getFecha() const {
    return fecha;
}

string CitaMedica::getHora() const {
    return hora;
}

DetalleAtencion CitaMedica::getDetalle() const {
    return detalle;
}

bool CitaMedica::estaActiva() const {
    return detalle.estado != "Cancelada";
}

void CitaMedica::setEstado(string nuevoEstado) {
    if (nuevoEstado == "Programada" || nuevoEstado == "Atendida" || nuevoEstado == "Cancelada") {
        detalle.estado = nuevoEstado;
    }
}

void CitaMedica::setFechaHora(string nuevaFecha, string nuevaHora) {
    if (!nuevaFecha.empty() && !nuevaHora.empty()) {
        fecha = nuevaFecha;
        hora = nuevaHora;
    }
}

bool CitaMedica::operator==(const CitaMedica& otra) const {
    if (codigo == otra.codigo) {
        return true;
    }
    // Solo hay cruce de horario si ambas citas estan activas (no canceladas)
    if (estaActiva() && otra.estaActiva()) {
        return especialidadMedico == otra.especialidadMedico &&
               fecha == otra.fecha &&
               hora == otra.hora;
    }
    return false;
}

bool CitaMedica::operator<(const CitaMedica& otra) const {
    if (fecha != otra.fecha) {
        return fecha < otra.fecha;
    }
    return hora < otra.hora;
}

ostream& operator<<(ostream& os, const CitaMedica& c) {
    os << "Cita [" << c.codigo << "] | Paciente DNI: " << c.dniPaciente
       << " | Esp: " << c.especialidadMedico
       << " | Fecha: " << c.fecha << " " << c.hora
       << " | Estado: " << c.detalle.estado
       << " | Motivo: " << c.detalle.motivo;
    return os;
}
