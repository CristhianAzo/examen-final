#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <ctime>
#include <map>
using namespace std;

set<string> correosUsados;

class Empleado {
private:
    int carnet;
    string nombre;
    string fechaNacimiento;
    string categoria;
    double salario;
    string direccion;
    string telefono ;
    string correo;
    
    int calcularEdad() const {
        int dd, mm, yyyy;
        sscanf(fechaNacimiento.c_str(), "%d/%d/%d", &dd, &mm, &yyyy);
        
        time_t t = time(0);
        struct tm *now = localtime(&t);
        int edad = now->tm_year + 1900 - yyyy;
        
        if (now->tm_mon + 1 < mm || (now->tm_mon + 1 == mm && now->tm_mday < dd)) {
            edad--;
        }
        
        return edad;
    }

public :
    Empleado(int carnet, string nombre, string fechaNacimiento, string categoria, double salario, string direccion, string telefono, string correo) 
        : carnet(carnet), nombre(nombre), fechaNacimiento(fechaNacimiento), categoria(categoria), salario(salario), direccion(direccion), telefono(telefono) 
    {
        if (categoria != "Administrador" && categoria != "Operario" && categoria != "Peon") {
            throw invalid_argument("Categoria invalida.");
        }

        if (correosUsados.find(correo) != correosUsados.end()) {
            throw invalid_argument("El correo ya stá en uso.");
        }

        this->correo = correo;
        correosUsados.insert(correo);

        if (direccion.empty()) {
            this->direccion = "San Jose";
        } else {
            this->direccion = direccion;
        }

        this->telefono = telefono;
        this->carnet = carnet;
        this->nombre = nombre;  
        this->fechaNacimiento = fechaNacimiento; 
        this->categoria = categoria;    
        this->correo = correo;

        // Now that all members are initialized, check edad
        int edad = this->calcularEdad();
        if (edad < 18) {
            throw invalid_argument("El empleado debe ser mayor de edad.");
        }
        if (salario < 250000 || salario > 500000) {
            this->salario = 250000;
        } else {
            this->salario = salario;
        }
    }
        
        
        int getCarnet() const {
            return carnet;
        }
        string getNombre() const {
            return nombre;
        }
        string getFechaNacimiento() const {
            return fechaNacimiento;
        }   

        string getCategoria() const {
            return categoria;
        }
        double getSalario() const {
            return salario;
        }
        string getDireccion() const {
            return direccion;
        }
        string getTelefono() const {
            return telefono;
        }
        string getCorreo() const {
            return correo;
        }

        void setNombre(const string& n) {nombre = n; }
        void setcategoria(const string& c) { categoria = c; }
        void setSalario(double s) {
            if (s >= 250000 || s <= 500000) { salario = s; }
       }
        void setDireccion(const string& dir) { direccion = dir; }
        void setTelefono(const string& tel) { telefono = tel; }
         
        void mostrarInformacion() const {
            cout << "Carnet: " << carnet << endl;
            cout << "Nombre: " << nombre << endl;
            cout << "Fecha de Nacimiento: " << fechaNacimiento << endl;
            cout << "Categoria: " << categoria << endl;
            cout << "Salario: " << salario << endl;
            cout << "Direccion: " << direccion << endl;
            cout << "Telefono: " << telefono << endl;
            cout << "Correo: " << correo << endl;
        }



    };

    class Proyecto {
    private:
        int codigo;
        string nombre;
        string fechaInicio;
        string fechaFin;
 
        set<string> nombresProyectosUsados;
        public:
        Proyecto(int codigo, string nombre, string fechaInicio, string fechaFin) {
              if (nombresProyectosUsados.count(nombre) ) {

                throw invalid_argument("El nombre del proyecto ya ha sido registrado.");
              }

              nombresProyectosUsados.insert(nombre);

                this->codigo = codigo;
                this->nombre = nombre;
                this->fechaInicio = fechaInicio;
                this->fechaFin = fechaFin;
        }

        int getCodigo() const {
            return codigo;
        }   
        string getNombre() const {
            return nombre;
        }
        string getFechaInicio() const {
            return fechaInicio;
        }
        string getFechaFin() const {
            return fechaFin;
        }

        void setNombre(const string& n) { nombre = n; }
        void setFechaInicio(const string& fI) { fechaInicio = fI; }
        void setFechaFin(const string& fF) { fechaFin = fF; }

        void mostrarInformacion() const {
            cout << "Codigo: " << codigo << endl;
            cout << "Nombre: " << nombre << endl;
            cout << "Fecha de Inicio: " << fechaInicio << endl;
            cout << "Fecha de Fin: " << fechaFin << endl;
        }
    
    
    
    };
       
      set<string> nombresProyectosUsados;

      struct Asignacion {
        int carnetEmpleado;
        int codigoProyecto;
        string fechaAsignacion;
    };
    class gestor {
        private:
            vector<Empleado> empleados;
            vector<Proyecto> proyectos;
            vector<Asignacion> asignaciones;

        public:
            void agregarEmpleado(const Empleado& e) {
                empleados.push_back(e);           
            }
            void agregarProyecto(const Proyecto& p) {
                proyectos.push_back(p);
            }   
            void asignarEmpleadoAProyecto(int carnet,int codigoProyecto ) {
                for (const auto& a : asignaciones) {
                    if ( a.carnetEmpleado == carnet && a.codigoProyecto == codigoProyecto) {
                       cout << "Ya existe esta asignacion" << endl;
                        return;
                    }
                }
            time_t t = time(0);
             tm* now = localtime(&t);
              char fecha[11];
            strftime(fecha, 11, "%d/%m/%Y", now);

            asignaciones.push_back({carnet, codigoProyecto, fecha});
            cout << "Asignación realizada con éxito." << endl;
         }

            void listarEmpleadosDeProyecto(int codigoProyecto) {
            cout << "Empleados en el proyecto " << codigoProyecto << ":" << endl;
            for (const auto& a : asignaciones) {
            if (a.codigoProyecto == codigoProyecto) {
                for (const auto& e : empleados) {
                    if (e.getCarnet() == a.carnetEmpleado) {
                        cout << "- " << e.getNombre() << endl;
                     }
                    }
                }
            }
        }
              void listarProyectosDeEmpleado(int carnet) {
        cout << "Proyectos del empleado " << carnet << ":" << endl;
        for (const auto& a : asignaciones) {
            if (a.carnetEmpleado == carnet) {
                for (const auto& p : proyectos) {
                    if (p.getCodigo() == a.codigoProyecto) {
                        cout << "- " << p.getNombre() << endl;
                    }
                }
            }
        }
    }
 };

int main() {
    gestor sistema;
    int opcion;
do {
        cout << "\n--- MENU PRINCIPAL ---\n";
        cout << "1. Agregar empleado\n";
        cout << "2. Agregar proyecto\n";
        cout << "3. Asignar empleado a proyecto\n";
        cout << "4. Listar empleados de un proyecto\n";
        cout << "5. Listar proyectos de un empleado\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
if (opcion == 1) {
            int carnet;
            string nombre, fechaNacimiento, categoria, direccion, telefono, correo;
            double salario;
            cout << "Carnet: "; cin >> carnet;
            cout << "Nombre: "; cin.ignore(); getline(cin, nombre);
            cout << "Fecha de nacimiento (dd/mm/yyyy): "; getline(cin, fechaNacimiento);
            cout << "Categoria (Administrador/Operario/Peon): "; getline(cin, categoria);
            cout << "Salario: "; cin >> salario;
            cout << "Direccion: "; cin.ignore(); getline(cin, direccion);
            cout << "Telefono: "; getline(cin, telefono);
            cout << "Correo: "; getline(cin, correo);
            try {
                Empleado e(carnet, nombre, fechaNacimiento, categoria, salario, direccion, telefono, correo);
                sistema.agregarEmpleado(e);
                cout << "Empleado agregado correctamente.\n";
            } catch (exception& ex) {
                cout << "Error: " << ex.what() << endl;
            }
        } else if (opcion == 2) {
            int codigo;
            string nombre, fechaInicio, fechaFin;
            cout << "Codigo del proyecto: "; cin >> codigo;
            cout << "Nombre: "; cin.ignore(); getline(cin, nombre);
            cout << "Fecha de inicio (dd/mm/yyyy): "; getline(cin, fechaInicio);
            cout << "Fecha de fin (dd/mm/yyyy): "; getline(cin, fechaFin);
            try {
                Proyecto p(codigo, nombre, fechaInicio, fechaFin);
                sistema.agregarProyecto(p);
                cout << "Proyecto agregado correctamente.\n";
            } catch (exception& ex) {
                cout << "Error: " << ex.what() << endl;
            }
        } else if (opcion == 3) {
            int carnet, codigo;
            cout << "Carnet del empleado: "; cin >> carnet;
            cout << "Codigo del proyecto: "; cin >> codigo;
            sistema.asignarEmpleadoAProyecto(carnet, codigo);
        } else if (opcion == 4) {
            int codigo;
            cout << "Codigo del proyecto: "; cin >> codigo;
            sistema.listarEmpleadosDeProyecto(codigo);
        } else if (opcion == 5) {
            int carnet;
            cout << "Carnet del empleado: "; cin >> carnet;
            sistema.listarProyectosDeEmpleado(carnet);
            } 
        } while (opcion != 0);

    return 0;

}