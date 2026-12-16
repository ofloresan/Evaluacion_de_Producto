#include "SistemaCitas.h"
#include <iostream>

using namespace std;

SistemaCitas::SistemaCitas() : agenda(1), archivo("data") {}

bool SistemaCitas::existePaciente(int id) const {
    for (size_t i = 0; i < pacientes.size(); ++i)
        if (pacientes[i].getId() == id) return true;
    return false;
}

bool SistemaCitas::existeProfesional(int id) const {
    for (size_t i = 0; i < profesionales.size(); ++i)
        if (profesionales[i].getId() == id) return true;
    return false;
}

bool SistemaCitas::registrarPaciente(const Paciente& paciente) {
    if (existePaciente(paciente.getId())) return false;
    pacientes.push_back(paciente);
    return true;
}

bool SistemaCitas::registrarProfesional(const Profesional& profesional) {
    if (existeProfesional(profesional.getId())) return false;
    profesionales.push_back(profesional);
    return true;
}

bool SistemaCitas::registrarCita(const Cita& cita) {
    if (!existePaciente(cita.getPacienteId()) ||
        !existeProfesional(cita.getProfesionalId())) return false;
    return agenda.agregarCita(cita);
}

void SistemaCitas::listarPacientes() const {
    if (pacientes.empty()) { cout << "No hay pacientes.\n"; return; }
    for (size_t i = 0; i < pacientes.size(); ++i) mostrarPersona(pacientes[i]);
}

void SistemaCitas::listarProfesionales() const {
    if (profesionales.empty()) { cout << "No hay profesionales.\n"; return; }
    for (size_t i = 0; i < profesionales.size(); ++i) mostrarPersona(profesionales[i]);
}

void SistemaCitas::listarCitas() const { agenda.listarCitas(); }

void SistemaCitas::buscarPaciente(int id) const {
    for (size_t i = 0; i < pacientes.size(); ++i) {
        if (pacientes[i].getId() == id) {
            mostrarPersona(pacientes[i]);
            return;
        }
    }
    cout << "Paciente no encontrado.\n";
}

bool SistemaCitas::cambiarEstadoCita(int codigo, const string& estado) {
    return agenda.cambiarEstadoCita(codigo, estado);
}

bool SistemaCitas::eliminarCita(int codigo) {
    return agenda.eliminarCita(codigo);
}

void SistemaCitas::ordenarCitas() { agenda.ordenarPorFecha(); }

void SistemaCitas::mostrarPersona(const Persona& persona) const {
    persona.mostrarDatos();
}

void SistemaCitas::guardarDatos() const {
    bool a = archivo.guardarPacientes(pacientes);
    bool b = archivo.guardarProfesionales(profesionales);
    bool c = archivo.guardarCitas(agenda);
    if (a && b && c) cout << "Datos guardados correctamente.\n";
    else cout << "No se pudieron guardar todos los archivos. Verifique que exista la carpeta data.\n";
}

void SistemaCitas::cargarDatos() {
    bool a = archivo.cargarPacientes(pacientes);
    bool b = archivo.cargarProfesionales(profesionales);
    bool c = archivo.cargarCitas(agenda);
    if (a || b || c) cout << "Se cargaron los archivos de datos disponibles.\n";
    else cout << "No se encontraron archivos previos. Puede registrar datos nuevos.\n";
}

void SistemaCitas::generarReporte() const {
    if (archivo.generarReporte(pacientes, profesionales, agenda,
                               "reportes/reporte_ejemplo.txt"))
        cout << "Reporte generado en reportes/reporte_ejemplo.txt\n";
    else
        cout << "No se pudo generar el reporte. Verifique que exista la carpeta reportes.\n";
}
