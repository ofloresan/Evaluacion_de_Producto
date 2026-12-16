#include "ArchivoCitas.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <iostream>

using namespace std;

ArchivoCitas::ArchivoCitas(const string& carpeta) : carpetaDatos(carpeta) {}

bool ArchivoCitas::guardarPacientes(const vector<Paciente>& pacientes) const {
    ofstream archivo((carpetaDatos + "/pacientes.txt").c_str());
    if (!archivo) return false;
    for (size_t i = 0; i < pacientes.size(); ++i) {
        const Paciente& p = pacientes[i];
        archivo << p.getId() << '|' << p.getNombres() << '|' << p.getApellidos()
                << '|' << p.getTelefono() << '|' << p.getDni() << '|'
                << p.getFechaNacimiento() << '\n';
    }
    return true;
}

bool ArchivoCitas::guardarProfesionales(const vector<Profesional>& profesionales) const {
    ofstream archivo((carpetaDatos + "/profesionales.txt").c_str());
    if (!archivo) return false;
    for (size_t i = 0; i < profesionales.size(); ++i) {
        const Profesional& p = profesionales[i];
        archivo << p.getId() << '|' << p.getNombres() << '|' << p.getApellidos()
                << '|' << p.getTelefono() << '|' << p.getEspecialidad() << '|'
                << p.getNumeroColegiatura() << '\n';
    }
    return true;
}

bool ArchivoCitas::guardarCitas(const Agenda& agenda) const {
    ofstream archivo((carpetaDatos + "/citas.txt").c_str());
    if (!archivo) return false;
    const vector<Cita>& citas = agenda.getCitas();
    for (size_t i = 0; i < citas.size(); ++i) {
        const Cita& c = citas[i];
        archivo << c.getCodigo() << '|' << c.getPacienteId() << '|'
                << c.getProfesionalId() << '|' << c.getFecha() << '|'
                << c.getHora() << '|' << c.getMotivo() << '|'
                << c.getEstado() << '\n';
    }
    return true;
}

bool ArchivoCitas::cargarPacientes(vector<Paciente>& pacientes) const {
    ifstream archivo((carpetaDatos + "/pacientes.txt").c_str());
    if (!archivo) return false;
    pacientes.clear();
    string linea;
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string campo[6];
        for (int i = 0; i < 6; ++i) if (!getline(ss, campo[i], '|')) campo[i] = "";
        if (campo[0].empty()) continue;
        pacientes.push_back(Paciente(atoi(campo[0].c_str()), campo[1],
            campo[2], campo[3], campo[4], campo[5]));
    }
    return true;
}

bool ArchivoCitas::cargarProfesionales(vector<Profesional>& profesionales) const {
    ifstream archivo((carpetaDatos + "/profesionales.txt").c_str());
    if (!archivo) return false;
    profesionales.clear();
    string linea;
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string campo[6];
        for (int i = 0; i < 6; ++i) if (!getline(ss, campo[i], '|')) campo[i] = "";
        if (campo[0].empty()) continue;
        profesionales.push_back(Profesional(atoi(campo[0].c_str()), campo[1],
            campo[2], campo[3], campo[4], campo[5]));
    }
    return true;
}

bool ArchivoCitas::cargarCitas(Agenda& agenda) const {
    ifstream archivo((carpetaDatos + "/citas.txt").c_str());
    if (!archivo) return false;
    agenda.limpiar();
    string linea;
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string campo[7];
        for (int i = 0; i < 7; ++i) if (!getline(ss, campo[i], '|')) campo[i] = "";
        if (campo[0].empty()) continue;
        Cita cita(atoi(campo[0].c_str()), atoi(campo[1].c_str()),
            atoi(campo[2].c_str()), campo[3], campo[4], campo[5], campo[6]);
        agenda.agregarCita(cita);
    }
    return true;
}

bool ArchivoCitas::generarReporte(const vector<Paciente>& pacientes,
                                  const vector<Profesional>& profesionales,
                                  const Agenda& agenda,
                                  const string& ruta) const {
    ofstream archivo(ruta.c_str());
    if (!archivo) return false;
    archivo << "REPORTE DEL SISTEMA DE CITAS MEDICAS\n";
    archivo << "====================================\n\n";
    archivo << "PACIENTES REGISTRADOS: " << pacientes.size() << "\n";
    archivo << "PROFESIONALES REGISTRADOS: " << profesionales.size() << "\n\n";
    archivo << "LISTADO DE CITAS\n";
    archivo << "----------------\n";
    const vector<Cita>& citas = agenda.getCitas();
    for (size_t i = 0; i < citas.size(); ++i) archivo << citas[i] << '\n';
    return true;
}
