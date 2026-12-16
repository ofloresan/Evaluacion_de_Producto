#ifndef SISTEMACITAS_H
#define SISTEMACITAS_H

#include "Paciente.h"
#include "Profesional.h"
#include "Agenda.h"
#include "ArchivoCitas.h"
#include <vector>

using namespace std;

class SistemaCitas {
private:
    vector<Paciente> pacientes;
    vector<Profesional> profesionales;
    Agenda agenda;
    ArchivoCitas archivo;

    bool existePaciente(int id) const;
    bool existeProfesional(int id) const;

public:
    SistemaCitas();

    bool registrarPaciente(const Paciente& paciente);
    bool registrarProfesional(const Profesional& profesional);
    bool registrarCita(const Cita& cita);

    void listarPacientes() const;
    void listarProfesionales() const;
    void listarCitas() const;
    void buscarPaciente(int id) const;
    bool cambiarEstadoCita(int codigo, const string& estado);
    bool eliminarCita(int codigo);
    void ordenarCitas();

    void mostrarPersona(const Persona& persona) const;
    void guardarDatos() const;
    void cargarDatos();
    void generarReporte() const;
};

#endif
