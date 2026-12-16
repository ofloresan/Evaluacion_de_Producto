#include "Cita.h"

using namespace std;

Cita::Cita()
    : codigo(0), pacienteId(0), profesionalId(0),
      fecha(""), hora(""), motivo(""), estado("Pendiente") {}

Cita::Cita(int codigo, int pacienteId, int profesionalId,
           const string& fecha, const string& hora,
           const string& motivo, const string& estado)
    : codigo(codigo), pacienteId(pacienteId), profesionalId(profesionalId),
      fecha(fecha), hora(hora), motivo(motivo), estado(estado) {}

int Cita::getCodigo() const { return codigo; }
int Cita::getPacienteId() const { return pacienteId; }
int Cita::getProfesionalId() const { return profesionalId; }
string Cita::getFecha() const { return fecha; }
string Cita::getHora() const { return hora; }
string Cita::getMotivo() const { return motivo; }
string Cita::getEstado() const { return estado; }

void Cita::cambiarEstado(const string& nuevoEstado) {
    estado = nuevoEstado;
}

void Cita::mostrarCita() const {
    cout << *this;
}

ostream& operator<<(ostream& salida, const Cita& cita) {
    salida << "Codigo: " << cita.codigo
           << " | Paciente ID: " << cita.pacienteId
           << " | Profesional ID: " << cita.profesionalId
           << " | Fecha: " << cita.fecha
           << " | Hora: " << cita.hora
           << " | Motivo: " << cita.motivo
           << " | Estado: " << cita.estado;
    return salida;
}
