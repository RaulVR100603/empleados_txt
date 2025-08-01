#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Empleado {
    string nombreEmpresa;
    string periodo;
    string codigoEmpleado;
    string nombreEmpleado;
    string departamento;
    double sueldo;
    double bonos;
    double servicioMedico;
    double impuestos;
    double totalPercepciones;
    double totalDeducciones;
    double sueldoNeto;
};

void agregarEmpleado();
void mostrarEmpleados();
void eliminarEmpleado();
void calcularDeducciones(Empleado &emp);
void calcularPercepciones(Empleado &emp);

void agregarEmpleado() {
    ofstream escritura("nomina.csv", ios::out | ios::app);
    if (!escritura) {
        cout << "Error al crear el archivo" << endl;
        return;
    }

    Empleado emp;
    cout << "Nombre de la empresa: ";
    getline(cin, emp.nombreEmpresa);
    cout << "Periodo: ";
    getline(cin, emp.periodo);
    cout << "Código del empleado: ";
    getline(cin, emp.codigoEmpleado);
    cout << "Nombre del empleado: ";
    getline(cin, emp.nombreEmpleado);
    cout << "Departamento: ";
    getline(cin, emp.departamento);
    cout << "Sueldo: ";
    cin >> emp.sueldo;
    cout << "Bonos: ";
    cin >> emp.bonos;
    cin.ignore(); // Limpiar el buffer

    // Calcular deducciones y percepciones
    calcularDeducciones(emp);
    calcularPercepciones(emp);

    escritura << emp.nombreEmpresa << ";" << emp.periodo << ";" << emp.codigoEmpleado << ";"
              << emp.nombreEmpleado << ";" << emp.departamento << ";" << emp.sueldo << ";"
              << emp.bonos << ";" << emp.servicioMedico << ";" << emp.impuestos << ";"
              << emp.totalPercepciones << ";" << emp.totalDeducciones << ";"
              << emp.sueldoNeto << ";" << endl;

    escritura.close();
    cout << "Empleado agregado correctamente." << endl;
}

void mostrarEmpleados() {
    ifstream lectura("nomina.csv");
    if (!lectura) {
        cout << "Error al abrir el archivo para lectura" << endl;
        return;
    }

    cout << "\nMostrando empleados guardados:\n";
    string linea;
    while (getline(lectura, linea)) {
        cout << linea << endl;
    }
    lectura.close();
}

void eliminarEmpleado() {
    ifstream lectura("nomina.csv");
    if (!lectura) {
        cout << "Error al abrir el archivo para lectura" << endl;
        return;
    }

    string codigoBuscado;
    cout << "Escribe el código del empleado a eliminar: ";
    cin >> codigoBuscado;
    cin.ignore();

    vector<string> registros;
    string linea;

    // Leer todos los registros
    while (getline(lectura, linea)) {
        registros.push_back(linea);
    }
    lectura.close();

    // Reescribir el archivo sin el empleado a eliminar
    ofstream escritura("nomina.csv", ios::out | ios::trunc);
    if (!escritura) {
        cout << "Error al abrir el archivo para escritura" << endl;
        return;
    }

    int eliminados = 0;
    for (size_t i = 0; i < registros.size(); i++) {
        size_t pos = registros[i].find(';');
        if (pos != string::npos) {
            string codigo = registros[i].substr(2 * pos + 1, pos);
            if (codigo == codigoBuscado) {
                eliminados++;
                continue; // No escribir este registro, se elimina
            }
        }
        escritura << registros[i] << endl;
    }
    escritura.close();
    cout << "Se eliminaron " << eliminados << " registros con el código " << codigoBuscado << endl;
}

void calcularDeducciones(Empleado &emp) {
    emp.servicioMedico = emp.sueldo * 0.02;
    emp.impuestos = emp.sueldo * 0.06;
    emp.totalDeducciones = emp.servicioMedico + emp.impuestos;
}

void calcularPercepciones(Empleado &emp) {
    emp.totalPercepciones = emp.sueldo + emp.bonos;
    emp.sueldoNeto = emp.totalPercepciones - emp.totalDeducciones;
}

int main() {
    int opcion;
    do {
        cout << "\nMenu de opciones:\n";
        cout << "1. Agregar empleado\n";
        cout << "2. Mostrar empleados\n";
        cout << "3. Eliminar empleado\n";
        cout << "4. Salir\n";
        cout << "Elige una opción: ";
        cin >> opcion;
        cin.ignore(); 

        switch (opcion) {
            case 1:
                agregarEmpleado();
                break;
            case 2:
                mostrarEmpleados();
                break;
            case 3:
                eliminarEmpleado();
                break;
            case 4:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opción inválida. Intenta de nuevo." << endl;
        }
    } while (opcion != 4);

    return 0;
}
