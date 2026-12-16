#ifndef ARCHIVOCITAS_H
#define ARCHIVOCITAS_H

#include "Paciente.h"
#include "Profesional.h"
#include "Agenda.h"
#include <string>
#include <vector>

using namespace std;

class ArchivoCitas {
private:
    string carpetaDatos;

public:
    explicit ArchivoCitas(const string& carpeta = "data");

    bool guardarPacientes(const vector<Paciente>& pacientes) const;
    bool guardarProfesionales(const vector<Profesional>& profesionales) const;
    bool guardarCitas(const Agenda& agenda) const;

    bool cargarPacientes(vector<Paciente>& pacientes) const;
    bool cargarProfesionales(vector<Profesional>& profesionales) const;
    bool cargarCitas(Agenda& agenda) const;

    bool generarReporte(const vector<Paciente>& pacientes,
                        const vector<Profesional>& profesionales,
                        const Agenda& agenda,
                        const string& ruta) const;
};

#endif
