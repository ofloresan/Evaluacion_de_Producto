#include "SistemaCitas.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        cout << "Ingrese un numero valido.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string leerTexto(const string& mensaje) {
    string valor;
    cout << mensaje;
    getline(cin, valor);
    return valor;
}

int main() {
    SistemaCitas sistema;
    sistema.cargarDatos();

    int opcion;
    do {
        cout << "\n===== SISTEMA DE GESTION DE CITAS MEDICAS =====\n";
        cout << "1. Registrar paciente\n";
        cout << "2. Registrar profesional\n";
        cout << "3. Registrar cita\n";
        cout << "4. Listar pacientes\n";
        cout << "5. Listar profesionales\n";
        cout << "6. Listar citas\n";
        cout << "7. Buscar paciente por ID\n";
        cout << "8. Cambiar estado de una cita\n";
        cout << "9. Ordenar citas por fecha\n";
        cout << "12. Eliminar cita\n";
        cout << "10. Guardar datos\n";
        cout << "11. Generar reporte\n";
        cout << "0. Guardar y salir\n";

        opcion = leerEntero("Seleccione una opcion: ");

        if (opcion == 1) {
            int id = leerEntero("ID del paciente: ");
            string nombres = leerTexto("Nombres: ");
            string apellidos = leerTexto("Apellidos: ");
            string telefono = leerTexto("Telefono: ");
            string dni = leerTexto("DNI: ");
            string nacimiento = leerTexto("Fecha de nacimiento: ");
            if (sistema.registrarPaciente(Paciente(id, nombres, apellidos,
                                                   telefono, dni, nacimiento)))
                cout << "Paciente registrado.\n";
            else cout << "No se registro: el ID ya existe.\n";
        } else if (opcion == 2) {
            int id = leerEntero("ID del profesional: ");
            string nombres = leerTexto("Nombres: ");
            string apellidos = leerTexto("Apellidos: ");
            string telefono = leerTexto("Telefono: ");
            string especialidad = leerTexto("Especialidad: ");
            string colegiatura = leerTexto("Numero de colegiatura: ");
            if (sistema.registrarProfesional(Profesional(id, nombres, apellidos,
                    telefono, especialidad, colegiatura)))
                cout << "Profesional registrado.\n";
            else cout << "No se registro: el ID ya existe.\n";
        } else if (opcion == 3) {
            int codigo = leerEntero("Codigo de cita: ");
            int paciente = leerEntero("ID del paciente: ");
            int profesional = leerEntero("ID del profesional: ");
            string fecha = leerTexto("Fecha (AAAA-MM-DD): ");
            string hora = leerTexto("Hora (HH:MM): ");
            string motivo = leerTexto("Motivo: ");
            if (sistema.registrarCita(Cita(codigo, paciente, profesional,
                    fecha, hora, motivo, "Pendiente")))
                cout << "Cita registrada.\n";
            else cout << "No se registro. Verifique IDs y codigo de cita.\n";
        } else if (opcion == 4) sistema.listarPacientes();
        else if (opcion == 5) sistema.listarProfesionales();
        else if (opcion == 6) sistema.listarCitas();
        else if (opcion == 7) sistema.buscarPaciente(leerEntero("ID del paciente: "));
        else if (opcion == 8) {
            int codigo = leerEntero("Codigo de cita: ");
            string estado = leerTexto("Nuevo estado (Pendiente/Atendida/Cancelada): ");
            if (sistema.cambiarEstadoCita(codigo, estado))
                cout << "Estado actualizado.\n";
            else cout << "Cita no encontrada.\n";
        } else if (opcion == 9) {
            sistema.ordenarCitas();
            cout << "Citas ordenadas por fecha y hora.\n";
        } else if (opcion == 10) sistema.guardarDatos();
        else if (opcion == 11) sistema.generarReporte();
        else if (opcion == 12) {
            int codigo = leerEntero("Codigo de la cita que desea eliminar: ");
            if (sistema.eliminarCita(codigo)) cout << "Cita eliminada.\n";
            else cout << "No se encontro la cita.\n";
        }
        else if (opcion != 0) cout << "Opcion no valida.\n";

    } while (opcion != 0);

    sistema.guardarDatos();
    cout << "Hasta luego.\n";
    return 0;
}
