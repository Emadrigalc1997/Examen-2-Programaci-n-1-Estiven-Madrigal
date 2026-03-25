#include <iostream>
using namespace std;

// Valores constantes para el programa
const int limite = 180;
const int DiasDeSemana = 7;
const int HorasDeDia = 8;

// Arreglos paralelos de los pacientes
int CodigoPersona[limite];
string NombrePersona[limite];
int TotalDePersonas = 0;

// Arreglos paralelos de los doctores
string DoctorNombre[limite];
string DoctorArea[limite];
int TotalDeDoctores = 0;

// Agenda para dar las citas correspondientes
string AgendaCitas[DiasDeSemana][HorasDeDia];

// El arreglo para almacenar el indice del doctor registrado
int AgendaDoctor[DiasDeSemana][HorasDeDia]; 

// Para ver los reportes de pacientes y medicos
int ConteoPorDia[DiasDeSemana] = {0};
int ConteoPorDoctor[limite] = {0};

// Para ver lo relacionado con datos de las enfermedades
string ListaEnfermedades[165];
int FrecuenciaEnfermedad[165];
int EnfermedadesGuardadas = 0;

// Arreglo con los dias de la semana
string DiasSemana[DiasDeSemana] = {"Lunes", "Martes", "Miércoles", "Jueves", "Viernes", "Sábado", "Domingo"};

// Como verificar la persona
bool ExistePersona(string nombre) {
for (int i = 0; i < TotalDePersonas; i++) {
if (NombrePersona[i] == nombre) return true;
}
return false;
}

// Como verificar el codigo unico
bool ExisteCodigo(int codigo) {
for (int i = 0; i < TotalDePersonas; i++) {
if (CodigoPersona[i] == codigo) return true;
}
return false;
}

// Como registrar una persona
void InsertarPersona() {
cout << "\n-- Nueva Persona --\n";

if (TotalDePersonas >= limite) {
cout << "Capacidad llena\n";
return;
}

int codigo;
cout << "Codigo: ";
cin >> codigo;

if (ExisteCodigo(codigo)) {
cout << "Codigo ya existe\n";
return;
}

string nombre;
cout << "Nombre: ";
cin.ignore();
getline(cin, nombre);

CodigoPersona[TotalDePersonas] = codigo;
NombrePersona[TotalDePersonas] = nombre;
TotalDePersonas++;

cout << "Registrado correctamente\n";
}

// Como ver las personas
void ListarPersonas() {
cout << "\n-- Personas --\n";
for (int i = 0; i < TotalDePersonas; i++) {
cout << "Codigo: " << CodigoPersona[i]
<< " Nombre: " << NombrePersona[i] << endl;
}
}

// Como registrar un doctor
void InsertarDoctor() {
cout << "\n-- Nuevo Doctor --\n";

if (TotalDeDoctores >= limite) {
cout << "Capacidad llena\n";
return;
}

string nombre;
cout << "Nombre: ";
cin.ignore();
getline(cin, nombre);

string area;
cout << "Especialidad: ";
getline(cin, area);

DoctorNombre[TotalDeDoctores] = nombre;
DoctorArea[TotalDeDoctores] = area;

TotalDeDoctores++;
cout << "Doctor registrado\n";
}

// Como ver los doctores
void ListarDoctores() {
cout << "\n--- Doctores ---\n";
for (int i = 0; i < TotalDeDoctores; i++) {
cout << DoctorNombre[i] << " - " << DoctorArea[i] << endl;
}
}

// Como guardar datos de enfermedad
void GuardarEnfermedad() {
string EnfermedadAnotada;
cout << "Enfermedad: ";
cin.ignore();
getline(cin, EnfermedadAnotada);

for (int i = 0; i < EnfermedadesGuardadas; i++) {
if (ListaEnfermedades[i] == EnfermedadAnotada) {
FrecuenciaEnfermedad[i]++;
return;
}
}

ListaEnfermedades[EnfermedadesGuardadas] = EnfermedadAnotada;
FrecuenciaEnfermedad[EnfermedadesGuardadas] = 1;
EnfermedadesGuardadas++;
}

// Como crear una cita
void CrearCita() {
string nombre, diaNombre;
int hora, dia;
bool diaValido = false;

cout << "\n-- Nueva Cita --\n";

cout << "Paciente: ";
cin.ignore();
getline(cin, nombre);

if (!ExistePersona(nombre)) {
cout << "No existe\n";
return;
}

cout << "Dia de la cita (Lunes a Domingo): ";
getline(cin, diaNombre);

// Como convertir el nombre del día a un indice
for (int i = 0; i < DiasDeSemana; i++) {
if (diaNombre == DiasSemana[i]) {
dia = i;
diaValido = true;
break;
}
}

if (!diaValido) {
cout << "Dia invalido\n";
return;
}

cout << "Hora de la cita (8-15): ";
cin >> hora;

if (hora < 8 || hora > 15) {
cout << "Hora invalida\n";
return;
}

int horaIndice = hora - 8;

// Verificar si la hora está libre
if (AgendaCitas[dia][horaIndice] != "") {
cout << "Ocupado\n";
return;
}

// Seleccionar doctor
if (TotalDeDoctores == 0) {
cout << "No hay doctores registrados\n";
return;
}

cout << "Seleccione doctor:\n";
for (int i = 0; i < TotalDeDoctores; i++) {
cout << i << ". " << DoctorNombre[i] << " - " << DoctorArea[i] << endl;
}

int docIndice;
cin >> docIndice;
if (docIndice < 0 || docIndice >= TotalDeDoctores) {
cout << "Doctor invalido\n";
return;
}

// Guardar la cita
AgendaCitas[dia][horaIndice] = nombre;
AgendaDoctor[dia][horaIndice] = docIndice;
ConteoPorDia[dia]++;
ConteoPorDoctor[docIndice]++;

cout << "Cita creada\n";

// Guardar enfermedad asociada
GuardarEnfermedad();
}

// Como eliminar una cita
void EliminarCita() {
string diaNombre;
int hora, dia;
bool diaValido = false;

cout << "\n-- Eliminar Cita --\n";

cout << "Dia de la cita (Lunes a Domingo): ";
cin.ignore();
getline(cin, diaNombre);

for (int i = 0; i < DiasDeSemana; i++) {
if (diaNombre == DiasSemana[i]) {
dia = i;
diaValido = true;
break;
}
}

if (!diaValido) {
cout << "Dia invalido\n";
return;
}

cout << "Hora de la cita (8-15): ";
cin >> hora;

if (hora < 8 || hora > 15) {
cout << "Hora invalida\n";
return;
}

int horaIndice = hora - 8;

if (AgendaCitas[dia][horaIndice] == "") {
cout << "No hay cita\n";
} else {
int docIndice = AgendaDoctor[dia][horaIndice];
AgendaCitas[dia][horaIndice] = "";
AgendaDoctor[dia][horaIndice] = -1;
ConteoPorDia[dia]--;
ConteoPorDoctor[docIndice]--;
cout << "Cita eliminada\n";
}
}

// Como ver la agenda
void VerAgenda() {
cout << "\n-- Agenda --\n";
for (int i = 0; i < DiasDeSemana; i++) {
cout << DiasSemana[i] << ":\n";
for (int f = 0; f < HorasDeDia; f++) {
int horaReal = 8 + f;
cout << "Hora " << horaReal << ":00 - ";
if (AgendaCitas[i][f] == "")
cout << "Libre";
else {
int docIndice = AgendaDoctor[i][f];
cout << AgendaCitas[i][f];
if (docIndice >= 0)
cout << " (Doctor: " << DoctorNombre[docIndice] << ")";
}
cout << endl;
}
cout << endl;
}
}

// Como ver los reportes
void VerReporteDias() {
cout << "\n--- Pacientes por dia ---\n";
for (int i = 0; i < DiasDeSemana; i++) {
cout << DiasSemana[i] << ": " << ConteoPorDia[i] << endl;
}
}

void VerReporteDoctores() {
cout << "\n--- Citas por doctor ---\n";
for (int i = 0; i < TotalDeDoctores; i++) {
cout << DoctorNombre[i] << ": " << ConteoPorDoctor[i] << endl;
}
}

void VerReporteEnfermedades() {
cout << "\n--- Enfermedades ---\n";
for (int i = 0; i < EnfermedadesGuardadas; i++) {
cout << ListaEnfermedades[i] << ": " << FrecuenciaEnfermedad[i] << endl;
}
}

// Menu de los reportes
void SubmenuReportes() {
int opcionElegida;

do {
cout << "\n-- Reportes --\n";
cout << "1. Por dia\n";
cout << "2. Por doctor\n";
cout << "3. Enfermedades\n";
cout << "4. Salir\n";
cout << "Opcion: ";
cin >> opcionElegida;

switch(opcionElegida) {
case 1: VerReporteDias(); break;
case 2: VerReporteDoctores(); break;
case 3: VerReporteEnfermedades(); break;
default: if(opcionElegida != 4) cout << "Opcion invalida\n";
}

} while(opcionElegida != 4);
}

// Menu principal
void SistemaPrincipal() {
int opcionElegida;

do {
cout << "\n=== SISTEMA CLINICO DE LA UTC ===\n";
cout << "1. Registrar persona\n";
cout << "2. Ver personas\n";
cout << "3. Registrar doctor\n";
cout << "4. Ver doctores\n";
cout << "5. Nueva cita\n";
cout << "6. Ver agenda\n";
cout << "7. Eliminar cita\n";
cout << "8. Reportes\n";
cout << "9. Salir\n";
cout << "Opcion: ";
cin >> opcionElegida;

switch (opcionElegida) {
case 1: InsertarPersona(); break;
case 2: ListarPersonas(); break;
case 3: InsertarDoctor(); break;
case 4: ListarDoctores(); break;
case 5: CrearCita(); break;
case 6: VerAgenda(); break;
case 7: EliminarCita(); break;
case 8: SubmenuReportes(); break;
case 9: cout << "Fin...\n"; break;
default: cout << "Error\n";
}

} while (opcionElegida != 9);
}

// Main 
int main() {
SistemaPrincipal();
return 0;
}

