#include "raylib.h"
#include "rlgl.h"
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cmath>
#include <cctype>
#include <utility>

using namespace std;

// ============================================================
// UNIVERSIDAD NACIONAL DEL ALTIPLANO - PUNO
// ESCUELA PROFESIONAL DE INGENIERÍA DE SISTEMAS
// Asignatura: Programación Orientada a Objetos (POO)
// Semestre II
// Estudiante: Deyvit Rafael Mamani ; Código: 260446
// Proyecto: Sistema de ventas de productos
// ============================================================

// Dimensiones iniciales (ahora la ventana es redimensionable)
static const int INIT_SCREEN_W = 1280;
static const int INIT_SCREEN_H = 800;

Color BG        = { 13, 17, 31, 255 };
Color PANEL     = { 22, 28, 47, 255 };
Color PANEL2    = { 29, 37, 60, 255 };
Color ACCENT    = { 80, 170, 255, 255 };
Color CYAN      = { 75, 225, 220, 255 };
Color TEXT      = { 239, 244, 255, 255 };
Color MUTED     = { 151, 164, 190, 255 };
Color GREEN_CUSTOM     = { 82, 220, 155, 255 };
Color ORANGE_CUSTOM    = { 255, 183, 87, 255 };
Color RED_CUSTOM       = { 255, 100, 120, 255 };

enum class RolUsuario { None, Admin, Proveedor, Cliente };

string money(double value) {
    stringstream ss;
    ss << "S/ " << fixed << setprecision(2) << value;
    return ss.str();
}

float ClampF(float v, float lo, float hi) {
    return max(lo, min(v, hi));
}

bool PointIn(Rectangle r, Vector2 p) {
    return CheckCollisionPointRec(p, r);
}

void DrawTextFit(const string& text, int x, int y, int maxWidth, int fontSize, Color color) {
    string shown = text;
    while (shown.size() > 3 && MeasureText(shown.c_str(), fontSize) > maxWidth) {
        shown.pop_back();
        if (shown.size() > 3) shown = shown.substr(0, shown.size() - 3) + "...";
    }
    DrawText(shown.c_str(), x, y, fontSize, color);
}

void DrawButton(Rectangle r, const string& label, Color fill, bool hovered, int fontSize = 15) {
    Color c = hovered ? Color{ (unsigned char)min(255, fill.r + 18),
                               (unsigned char)min(255, fill.g + 18),
                               (unsigned char)min(255, fill.b + 18), 255 } : fill;
    DrawRectangleRounded(r, 0.25f, 10, c);
    int tw = MeasureText(label.c_str(), fontSize);
    DrawText(label.c_str(), (int)(r.x + (r.width - tw) / 2), (int)(r.y + (r.height - fontSize) / 2), fontSize, WHITE);
}

// ============================================================
// PILAR 1 Y 2: ENCAPSULAMIENTO Y HERENCIA (CLASE BASE Y DERIVADAS)
// ============================================================
struct Persona {
protected:
    string nombre;
    int edad;
    string dni;
public:
    Persona(string n, int e, string d) : nombre(n), edad(e), dni(d) {}
    virtual ~Persona() = default;
    string getNombre() const { return nombre; }
    int getEdad() const { return edad; }
    string getDni() const { return dni; }
    virtual string tipo() const = 0;
};

struct ClientePersona : public Persona {
    using Persona::Persona;
    string tipo() const override { return "Cliente"; }
};

struct Trabajador : public Persona {
    using Persona::Persona;
    string tipo() const override { return "Trabajador"; }
};

struct ProveedorPersona : public Persona {
    using Persona::Persona;
    string tipo() const override { return "Proveedor"; }
};

// ============================================================
// JERARQUÍA DE PRODUCTOS APLICANDO HERENCIA Y POLIMORFISMO
// ============================================================
class Producto {
protected:
    int id;
    string marca, nombre, color;
    double precio;
    int stock;
public:
    Producto(int i, string m, string n, string c, double p, int s)
        : id(i), marca(m), nombre(n), color(c), precio(p), stock(s) {}
    virtual ~Producto() = default;
    int getId() const { return id; }
    string getMarca() const { return marca; }
    string getNombre() const { return nombre; }
    string getColor() const { return color; }
    double getPrecio() const { return precio; }
    int getStock() const { return stock; }
    void setPrecio(double p) { precio = max(0.0, p); }
    void setStock(int s) { stock = max(0, s); }
    bool vender(int cantidad) {
        if (cantidad <= 0 || cantidad > stock) return false;
        stock -= cantidad;
        return true;
    }
    virtual string categoria() const = 0;
    virtual string especificacion() const = 0;
};

class Celular : public Producto {
    string gama;
public:
    Celular(int i, string m, string n, string c, double p, int s, string g)
        : Producto(i,m,n,c,p,s), gama(g) {}
    string categoria() const override { return "Celulares"; }
    string especificacion() const override { return "Gama " + gama; }
};

class Computadora : public Producto {
protected:
    string procesador, almacenamiento, ram, grafica, placa;
public:
    Computadora(int i, string m, string n, string c, double p, int s,
                string proc, string alm, string r, string g, string pl)
        : Producto(i,m,n,c,p,s), procesador(proc), almacenamiento(alm),
          ram(r), grafica(g), placa(pl) {}
    string especificacion() const override {
        return procesador + " / " + ram + " / " + almacenamiento;
    }
};

class Laptop : public Computadora {
public:
    using Computadora::Computadora;
    string categoria() const override { return "Laptops"; }
};

class ComputadoraGamer : public Computadora {
public:
    using Computadora::Computadora;
    string categoria() const override { return "PC Gamer"; }
};

class ComputadoraEmpresarial : public Computadora {
public:
    using Computadora::Computadora;
    string categoria() const override { return "PC Oficina"; }
};

struct ItemCarrito {
    int productoId;
    int cantidad;
};

struct Venta {
    int numero;
    double total;
    int unidades;
    string fecha;
    string clienteNombre;
};

// ============================================================
// CLASE CONTROLADORA DEL SISTEMA
// ============================================================
class TiendaTecnologica {
    string nombre;
    vector<unique_ptr<Persona>> personas;
    vector<unique_ptr<Producto>> productos;
    vector<Venta> ventas;
    vector<ItemCarrito> carrito;
    int siguienteVenta = 1;
    int siguienteIdProducto = 7;
public:
    TiendaTecnologica(string n) : nombre(move(n)) {}
    vector<unique_ptr<Producto>>& getProductos() { return productos; }
    const vector<unique_ptr<Persona>>& getPersonas() const { return personas; }
    const vector<Venta>& getVentas() const { return ventas; }
    vector<ItemCarrito>& getCarrito() { return carrito; }

    void agregarPersona(unique_ptr<Persona> p) { personas.push_back(move(p)); }
    void agregarProducto(unique_ptr<Producto> p) { productos.push_back(move(p)); }
    int getSiguienteIdProducto() { return siguienteIdProducto++; }

    void eliminarProducto(int id) {
        productos.erase(remove_if(productos.begin(), productos.end(),
            [id](const unique_ptr<Producto>& p){ return p->getId() == id; }), productos.end());
    }

    Producto* buscarProducto(int id) {
        for (auto& p : productos) if (p->getId() == id) return p.get();
        return nullptr;
    }
    int unidadesCarrito() const {
        int n = 0; for (const auto& i : carrito) n += i.cantidad; return n;
    }
    double totalCarrito() {
        double total = 0;
        for (const auto& i : carrito) {
            Producto* p = buscarProducto(i.productoId);
            if (p) total += p->getPrecio() * i.cantidad;
        }
        return total;
    }
    bool agregarAlCarrito(int id) {
        Producto* p = buscarProducto(id);
        if (!p || p->getStock() <= 0) return false;
        for (auto& i : carrito) {
            if (i.productoId == id) {
                if (i.cantidad >= p->getStock()) return false;
                i.cantidad++;
                return true;
            }
        }
        carrito.push_back({id,1});
        return true;
    }
    void cambiarCantidad(int id, int delta) {
        auto it = find_if(carrito.begin(), carrito.end(), [id](const ItemCarrito& i){ return i.productoId == id; });
        if (it == carrito.end()) return;
        Producto* p = buscarProducto(id);
        if (!p) { carrito.erase(it); return; }
        int nueva = it->cantidad + delta;
        if (nueva <= 0) carrito.erase(it);
        else if (nueva <= p->getStock()) it->cantidad = nueva;
    }
    void quitarDelCarrito(int id) {
        carrito.erase(remove_if(carrito.begin(), carrito.end(),
            [id](const ItemCarrito& i){ return i.productoId == id; }), carrito.end());
    }
    bool finalizarVenta(const string& clienteNom) {
        if (carrito.empty()) return false;
        for (const auto& i : carrito) {
            Producto* p = buscarProducto(i.productoId);
            if (!p || i.cantidad > p->getStock()) return false;
        }
        int units = unidadesCarrito();
        double total = totalCarrito();
        for (const auto& i : carrito) buscarProducto(i.productoId)->vender(i.cantidad);
        
        string nombreClienteFinal = clienteNom.empty() ? "Anónimo" : clienteNom;
        ventas.push_back({siguienteVenta++, total, units, "Hoy", nombreClienteFinal});
        carrito.clear();
        return true;
    }
    double ingresosTotales() const {
        double n = 0; for (const auto& v : ventas) n += v.total; return n;
    }
    int totalProductos() const {
        int n = 0; for (const auto& p : productos) n += p->getStock(); return n;
    }
    void cargarDatosDemo() {
        agregarPersona(make_unique<ClientePersona>("cliente", 20, "123456789"));
        agregarPersona(make_unique<ProveedorPersona>("TechSupplies S.A.C.", 0, "20601234567"));

        agregarProducto(make_unique<Celular>(1, "Samsung", "Galaxy A55", "Azul", 1299.00, 12, "Media"));
        agregarProducto(make_unique<Celular>(2, "Apple", "iPhone 15", "Negro", 3499.00, 7, "Alta"));
        agregarProducto(make_unique<Laptop>(3, "ASUS", "TUF Gaming F15", "Grafito", 3899.00, 5, "Intel i7", "1TB SSD", "16GB", "RTX 4060", "ASUS"));
        agregarProducto(make_unique<Laptop>(4, "Lenovo", "IdeaPad Slim 3", "Gris", 1899.00, 9, "Ryzen 5", "512GB SSD", "8GB", "Integrada", "Lenovo"));
        agregarProducto(make_unique<ComputadoraGamer>(5, "UNAP-SYSTEMS", "PC Gamer Nebula", "RGB", 5299.00, 3, "Ryzen 7", "1TB NVMe", "32GB", "RTX 4070", "B650"));
    }
};

enum class PantallaAdmin { Dashboard, Inventario, Ventas, Personas, AgregarProducto };
enum class PantallaProveedor { Catalogo, Suministros, AgregarProducto };
enum class PantallaCliente { Productos, Carrito };

class App {
    TiendaTecnologica tienda{"UNAP | SISTEMAS POO"};
    RolUsuario rolActual = RolUsuario::None;
    
    string inputEmail = "";
    string inputPass = "";
    int activeField = 0;

    string inputClienteUser = "";
    string clienteActualNombre = "";
    bool activeClientField = false;

    int selectedProductId = -1;
    string inputStockVal = "";

    int catSel = 0; 
    string newMarca = "", newNombre = "", newPrecio = "", newStock = "", newProc = "", newRAM = "", newAlm = "";
    int activeFormIdx = 0;

    PantallaAdmin pantallaAdmin = PantallaAdmin::Dashboard;
    PantallaProveedor pantallaProveedor = PantallaProveedor::Catalogo;
    PantallaCliente pantallaCliente = PantallaCliente::Productos;

    string categoriaActiva = "Todos";
    string busqueda;
    float anim = 0.0f;
    float toastTimer = 0.0f;
    string toast;
    Color toastColor = GREEN_CUSTOM;
    float bgPhase = 0;
    int scroll = 0;
    bool searchFocus = false;

    void showToast(const string& message, Color color = GREEN_CUSTOM) {
        toast = message; toastColor = color; toastTimer = 2.3f;
    }
    bool clicked(Rectangle r) const {
        return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && PointIn(r, GetMousePosition());
    }
    bool hovered(Rectangle r) const { return PointIn(r, GetMousePosition()); }

    void drawBackground() {
        ClearBackground(BG);
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();
        for (int i=0; i<22; i++) {
            float x = fmodf(i*83.0f + bgPhase*(12+i%4), (float)screenW);
            float y = 80.0f + fmodf(i*47.0f + sinf(bgPhase*0.7f+i)*18.0f, (float)screenH-100);
            DrawCircleV({x,y}, 1.5f + (i%3)*0.5f, Color{65,125,190,55});
        }
        DrawCircleGradient(screenW - 180, 110, 250, Color{40,100,180,22}, Color{13,17,31,0});
    }

    void handleTextInput(string& field, bool onlyNumbers = false) {
        int key = GetCharPressed();
        while (key > 0) {
            if (onlyNumbers) {
                if (key >= '0' && key <= '9' && field.size() < 10) field += (char)key;
            } else {
                if (key >= 32 && key <= 125 && field.size() < 40) field += (char)key;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !field.empty()) field.pop_back();
    }

    void drawLoginScreen() {
        drawBackground();
        int sw = GetScreenWidth();
        int sh = GetScreenHeight();
        
        // Centrar o distribuir paneles de login dinámicamente según la pantalla
        float panelW = 460;
        float panelH = 520;
        float startX = (sw - (panelW * 2 + 40)) / 2.0f;
        if (startX < 50) startX = 50;
        float startY = (sh - panelH) / 2.0f;
        if (startY < 50) startY = 50;

        // Panel de Acceso Administrador y Proveedor (Staff)
        DrawRectangleRounded({startX, startY, panelW, panelH}, 0.06f, 10, PANEL);
        DrawText("ACCESO DOCENTE / ADMIN", (int)startX + 75, (int)startY + 35, 18, WHITE);
        DrawText("Credenciales Académicas POO", (int)startX + 110, (int)startY + 65, 12, MUTED);

        Rectangle rEmail = {startX + 40, startY + 120, 380, 40};
        Rectangle rPass  = {startX + 40, startY + 200, 380, 40};

        DrawText("Correo electrónico:", (int)startX + 40, (int)startY + 100, 12, MUTED);
        DrawRectangleRounded(rEmail, 0.15f, 6, activeField == 1 ? Color{39,52,82,255} : PANEL2);
        DrawTextFit(inputEmail.empty() && activeField != 1 ? "******@asta.com" : inputEmail, (int)startX + 52, (int)startY + 132, 360, 13, inputEmail.empty() ? MUTED : WHITE);

        DrawText("Contraseña:", (int)startX + 40, (int)startY + 180, 12, MUTED);
        DrawRectangleRounded(rPass, 0.15f, 6, activeField == 2 ? Color{39,52,82,255} : PANEL2);
        string passMask(inputPass.size(), '*');
        DrawTextFit(inputPass.empty() && activeField != 2 ? "********" : passMask, (int)startX + 52, (int)startY + 212, 360, 13, inputPass.empty() ? MUTED : WHITE);

        if (clicked(rEmail)) { activeField = 1; activeClientField = false; }
        if (clicked(rPass))  { activeField = 2; activeClientField = false; }

        if (activeField == 1) handleTextInput(inputEmail);
        if (activeField == 2) handleTextInput(inputPass);

        Rectangle btnLogin = {startX + 40, startY + 270, 380, 45};
        DrawButton(btnLogin, "INGRESAR COMO ADMIN O PROVEEDOR", Color{43, 92, 151, 255}, hovered(btnLogin), 14);

        if (clicked(btnLogin)) {
            if (inputEmail == "EPIS@asta.com" && inputPass == "EPIS2026") {
                rolActual = RolUsuario::Admin;
                showToast("Acceso Administrador concedido", ACCENT);
            } else if (inputEmail == "SIS@asta.com" && inputPass == "SIS2026") {
                rolActual = RolUsuario::Proveedor;
                showToast("Acceso Proveedor concedido", BLACK);
            } else {
                showToast("Credenciales incorrectas", RED_CUSTOM);
            }
        }

        DrawText("• Admin: EPIS@asta.com", (int)startX + 40, (int)startY + 335, 10, TEXT);
        DrawText("• Proveedor: SIS@asta.com", (int)startX + 40, (int)startY + 360, 10, TEXT);

        // Panel de Acceso Cliente
        float clientX = startX + panelW + 40;
        DrawRectangleRounded({clientX, startY, panelW, panelH}, 0.06f, 10, PANEL);
        DrawText("ZONA DE CLIENTES", (int)clientX + 95, (int)startY + 35, 18, GREEN_CUSTOM);
        DrawText("Tienda Tecnológica - Ing. Sistemas UNAP", (int)clientX + 70, (int)startY + 65, 12, MUTED);

        Rectangle rClientUser = {clientX + 40, startY + 150, 380, 45};
        DrawText("Nombre de Cliente / Comprador:", (int)clientX + 40, (int)startY + 125, 13, MUTED);
        DrawRectangleRounded(rClientUser, 0.15f, 6, activeClientField ? Color{35,70,60,255} : PANEL2);
        DrawRectangleRoundedLines(rClientUser, 0.15f, 6, activeClientField ? GREEN_CUSTOM : Color{50,65,95,255});
        DrawTextFit(inputClienteUser.empty() && !activeClientField ? "Ej: yami sukejiro" : inputClienteUser, (int)clientX + 55, (int)startY + 163, 350, 15, inputClienteUser.empty() ? MUTED : WHITE);

        if (clicked(rClientUser)) { activeClientField = true; activeField = 0; }
        if (activeClientField) handleTextInput(inputClienteUser);

        Rectangle btnClientLogin = {clientX + 40, startY + 235, 380, 50};
        DrawButton(btnClientLogin, "ACCEDER A LA TIENDA", Color{35, 137, 107, 255}, hovered(btnClientLogin), 15);

        if (clicked(btnClientLogin)) {
            if (!inputClienteUser.empty()) {
                clienteActualNombre = inputClienteUser;
                rolActual = RolUsuario::Cliente;
                tienda.agregarPersona(make_unique<ClientePersona>(clienteActualNombre, 20, "260446"));
                showToast("Bienvenido, Cliente " + clienteActualNombre, GREEN_CUSTOM);
            } else {
                showToast("Ingrese un nombre válido", ORANGE_CUSTOM);
            }
        }

        DrawText("UNAP Puno - Ingeniería de Sistemas", (int)clientX + 40, (int)startY + 315, 11, MUTED);
    }

    void drawFormNuevoProducto(RolUsuario rol) {
        DrawRectangleRounded({260, 112, (float)(GetScreenWidth() - 296), (float)(GetScreenHeight() - 142)}, 0.04f, 10, PANEL);
        DrawText("REGISTRAR NUEVA COMPRA DE PRODUCTO (POO)", 285, 135, 15, CYAN);

        DrawText("Subclase / Categoría:", 285, 175, 12, MUTED);
        const char* cats[] = {"Celular", "Laptop", "PC Gamer", "PC"};
        for (int i=0; i<4; i++) {
            Rectangle r = {(float)(370 + i*135), 170.0f, 125.0f, 32.0f};
            DrawButton(r, cats[i], catSel == i ? Color{43,92,151,255} : PANEL2, hovered(r), 12);
            if (clicked(r)) catSel = i;
        }

        struct FieldDef { string label; string* val; int idx; };
        vector<FieldDef> fields = {
            {"Marca:", &newMarca, 1},
            {"Nombre del Objeto:", &newNombre, 2},
            {"Precio (S/):", &newPrecio, 3},
            {"Stock Inicial:", &newStock, 4},
            {"Procesador / Gama:", &newProc, 5},
            {"Memoria RAM:", &newRAM, 6},
            {"Almacenamiento:", &newAlm, 7}
        };

        int y = 220;
        for (auto& f : fields) {
            Rectangle r = {450, (float)y, 500, 36};
            DrawText(f.label.c_str(), 285, y + 10, 12, MUTED);
            DrawRectangleRounded(r, 0.15f, 6, activeFormIdx == f.idx ? Color{39,52,82,255} : PANEL2);
            DrawTextFit(f.val->empty() && activeFormIdx != f.idx ? "Escribir..." : *f.val, 462, y + 10, 480, 13, f.val->empty() ? MUTED : WHITE);

            if (clicked(r)) activeFormIdx = f.idx;
            if (activeFormIdx == f.idx) handleTextInput(*f.val, (f.idx == 3 || f.idx == 4));
            y += 48;
        }

        Rectangle btnGuardar = {450, (float)y + 10, 240, 45};
        Rectangle btnCancelar = {710, (float)y + 10, 240, 45};

        DrawButton(btnGuardar, "COMPRAR OBJETO", Color{35, 137, 107, 255}, hovered(btnGuardar), 13);
        DrawButton(btnCancelar, "CANCELAR", Color{104, 49, 67, 255}, hovered(btnCancelar), 13);

        if (clicked(btnGuardar)) {
            if (newMarca.empty() || newNombre.empty() || newPrecio.empty() || newStock.empty()) {
                showToast("Complete los campos requeridos", RED_CUSTOM);
            } else {
                int id = tienda.getSiguienteIdProducto();
                double p = atof(newPrecio.c_str());
                int s = atoi(newStock.c_str());

                if (catSel == 0) {
                    tienda.agregarProducto(make_unique<Celular>(id, newMarca, newNombre, "Negro", p, s, newProc.empty()?"Media":newProc));
                } else if (catSel == 1) {
                    tienda.agregarProducto(make_unique<Laptop>(id, newMarca, newNombre, "Gris", p, s, newProc, newAlm, newRAM, "Integrada", "Marca"));
                } else if (catSel == 2) {
                    tienda.agregarProducto(make_unique<ComputadoraGamer>(id, newMarca, newNombre, "RGB", p, s, newProc, newAlm, newRAM, "RTX", "Placa Gamer"));
                } else {
                    tienda.agregarProducto(make_unique<ComputadoraEmpresarial>(id, newMarca, newNombre, "Negro", p, s, newProc, newAlm, newRAM, "Integrada", "Placa Office"));
                }

                showToast("Objeto agregado exitosamente", GREEN_CUSTOM);
                newMarca = newNombre = newPrecio = newStock = newProc = newRAM = newAlm = "";
                if (rol == RolUsuario::Admin) pantallaAdmin = PantallaAdmin::Inventario;
                else pantallaProveedor = PantallaProveedor::Suministros;
            }
        }

        if (clicked(btnCancelar)) {
            if (rol == RolUsuario::Admin) pantallaAdmin = PantallaAdmin::Inventario;
            else pantallaProveedor = PantallaProveedor::Suministros;
        }
    }

    void drawSidebarAdmin() {
        Rectangle sidebar = {0, 0, 228, (float)GetScreenHeight()};
        DrawRectangleRec(sidebar, Color{17,22,39,255});
        DrawRectangle(0,0,4,GetScreenHeight(),ACCENT);
        DrawText("SISTEMAS UNAP", 20, 28, 20, WHITE);
        DrawText("MODO ADMINISTRADOR", 20, 55, 11, CYAN);
        DrawLine(24,91,202,91,Color{52,65,92,255});

        struct Nav { const char* label; const char* icon; PantallaAdmin page; };
        Nav nav[] = {
            {"Resumen", "01", PantallaAdmin::Dashboard},
            {"Inventario", "02", PantallaAdmin::Inventario},
            {"Ventas", "03", PantallaAdmin::Ventas},
            {"Directorio", "04", PantallaAdmin::Personas},
            {"+ Instancia", "05", PantallaAdmin::AgregarProducto}
        };
        int y = 125;
        for (auto& n : nav) {
            Rectangle r{15,(float)y,198,48};
            bool active = pantallaAdmin == n.page;
            if (active) {
                DrawRectangleRounded(r,0.22f,8,Color{35,76,125,255});
                DrawRectangleRounded({15,(float)y,4,48},0.5f,5,ACCENT);
            } else if (hovered(r)) DrawRectangleRounded(r,0.22f,8,Color{31,40,64,255});
            DrawText(n.icon,29,y+15,13,active?CYAN:MUTED);
            DrawText(n.label,62,y+14,15,active?WHITE:MUTED);
            if (clicked(r)) { pantallaAdmin=n.page; scroll=0; anim=0; }
            y += 57;
        }

        Rectangle btnSalir = {17, (float)GetScreenHeight() - 85, 194, 45};
        DrawButton(btnSalir, "Cerrar Sesión", Color{110, 48, 62, 255}, hovered(btnSalir), 14);
        if (clicked(btnSalir)) { rolActual = RolUsuario::None; inputEmail = inputPass = ""; activeField = 0; }
    }

    void drawSidebarProveedor() {
        Rectangle sidebar = {0, 0, 228, (float)GetScreenHeight()};
        DrawRectangleRec(sidebar, Color{17,22,39,255});
        DrawRectangle(0,0,4,GetScreenHeight(),ORANGE_CUSTOM);
        DrawText("SISTEMAS UNAP", 20, 28, 20, WHITE);
        DrawText("MODO PROVEEDOR", 20, 55, 11, ORANGE_CUSTOM);
        DrawLine(24,91,202,91,Color{52,65,92,255});

        Rectangle r1 = {15, 125, 198, 48};
        Rectangle r2 = {15, 182, 198, 48};
        Rectangle r3 = {15, 239, 198, 48};

        bool a1 = pantallaProveedor == PantallaProveedor::Catalogo;
        bool a2 = pantallaProveedor == PantallaProveedor::Suministros;
        bool a3 = pantallaProveedor == PantallaProveedor::AgregarProducto;

        if (a1) DrawRectangleRounded(r1, 0.22f, 8, Color{75, 56, 100, 255});
        else if (hovered(r1)) DrawRectangleRounded(r1, 0.22f, 8, Color{31,40,64,255});
        DrawText("01", 29, 140, 13, a1 ? ORANGE_CUSTOM : MUTED);
        DrawText("Catálogo", 62, 139, 14, a1 ? WHITE : MUTED);
        if (clicked(r1)) pantallaProveedor = PantallaProveedor::Catalogo;

        if (a2) DrawRectangleRounded(r2, 0.22f, 8, Color{75, 56, 100, 255});
        else if (hovered(r2)) DrawRectangleRounded(r2, 0.22f, 8, Color{31,40,64,255});
        DrawText("02", 29, 197, 13, a2 ? ORANGE_CUSTOM : MUTED);
        DrawText("Ajustar Stock", 62, 196, 14, a2 ? WHITE : MUTED);
        if (clicked(r2)) pantallaProveedor = PantallaProveedor::Suministros;

        if (a3) DrawRectangleRounded(r3, 0.22f, 8, Color{75, 56, 100, 255});
        else if (hovered(r3)) DrawRectangleRounded(r3, 0.22f, 8, Color{31,40,64,255});
        DrawText("03", 29, 254, 13, a3 ? ORANGE_CUSTOM : MUTED);
        DrawText("+ Instancia", 62, 253, 14, a3 ? WHITE : MUTED);
        if (clicked(r3)) pantallaProveedor = PantallaProveedor::AgregarProducto;

        Rectangle btnSalir = {17, (float)GetScreenHeight() - 85, 194, 45};
        DrawButton(btnSalir, "Cerrar Sesión", Color{110, 48, 62, 255}, hovered(btnSalir), 14);
        if (clicked(btnSalir)) { rolActual = RolUsuario::None; inputEmail = inputPass = ""; activeField = 0; }
    }

    void drawSidebarCliente() {
        Rectangle sidebar = {0, 0, 228, (float)GetScreenHeight()};
        DrawRectangleRec(sidebar, Color{17,22,39,255});
        DrawRectangle(0,0,4,GetScreenHeight(),GREEN_CUSTOM);
        DrawText("CLIENTE UNAP", 20, 25, 18, WHITE);
        DrawTextFit(clienteActualNombre, 20, 48, 180, 12, GREEN_CUSTOM);
        DrawText("ID: 260446", 20, 66, 11, MUTED);
        DrawLine(24,91,202,91,Color{52,65,92,255});

        Rectangle r1 = {15, 125, 198, 48};
        Rectangle r2 = {15, 182, 198, 48};

        bool a1 = pantallaCliente == PantallaCliente::Productos;
        bool a2 = pantallaCliente == PantallaCliente::Carrito;

        if (a1) DrawRectangleRounded(r1, 0.22f, 8, Color{35, 100, 80, 255});
        else if (hovered(r1)) DrawRectangleRounded(r1, 0.22f, 8, Color{31,40,64,255});
        DrawText("01", 29, 140, 13, a1 ? GREEN_CUSTOM : MUTED);
        DrawText("Catálogo POO", 62, 139, 14, a1 ? WHITE : MUTED);
        if (clicked(r1)) pantallaCliente = PantallaCliente::Productos;

        if (a2) DrawRectangleRounded(r2, 0.22f, 8, Color{35, 100, 80, 255});
        else if (hovered(r2)) DrawRectangleRounded(r2, 0.22f, 8, Color{31,40,64,255});
        DrawText("02", 29, 197, 13, a2 ? GREEN_CUSTOM : MUTED);
        DrawText(("Carrito (" + to_string(tienda.unidadesCarrito()) + ")").c_str(), 62, 196, 14, a2 ? WHITE : MUTED);
        if (clicked(r2)) pantallaCliente = PantallaCliente::Carrito;

        Rectangle btnSalir = {17, (float)GetScreenHeight() - 85, 194, 45};
        DrawButton(btnSalir, "Cambiar Usuario", Color{110, 48, 62, 255}, hovered(btnSalir), 13);
        if (clicked(btnSalir)) { rolActual = RolUsuario::None; inputClienteUser = ""; activeClientField = false; }
    }

    void drawHeader(const string& title, const string& subtitle, const string& rolStr) {
        int sw = GetScreenWidth();
        DrawText(title.c_str(), 260, 29, 26, WHITE);
        DrawText(subtitle.c_str(), 262, 62, 13, MUTED);
        DrawRectangleRounded({(float)(sw - 335), 28, 295, 43}, 0.25f, 10, PANEL);
        DrawCircle(sw - 314, 49, 5, GREEN_CUSTOM);
        DrawText(("UNAP-SIS | " + rolStr).c_str(), sw - 300, 41, 12, TEXT);
        DrawLine(260, 91, sw - 35, 91, Color{43,54,79,255});
    }

    void drawAdminDashboard() {
        drawHeader("Panel POO - Ingeniería de Sistemas", "Evaluación de Mitad de Semestre (Ciclo II)", "ADMIN");
        int stock = tienda.totalProductos();
        int salesCount = (int)tienda.getVentas().size();
        
        auto drawCard = [&](Rectangle r, string l, string v, string d, Color col) {
            DrawRectangleRounded(r, 0.12f, 10, PANEL);
            DrawRectangleRounded({r.x, r.y, 5, r.height}, 0.4f, 8, col);
            DrawText(l.c_str(), (int)r.x+20, (int)r.y+17, 12, MUTED);
            DrawText(v.c_str(), (int)r.x+20, (int)r.y+43, 24, WHITE);
            DrawText(d.c_str(), (int)r.x+20, (int)r.y+78, 11, col);
        };
        drawCard({260, 115, 300, 112}, "INGRESOS TOTALES", money(tienda.ingresosTotales()), "Simulación de Ventas", CYAN);
        drawCard({580, 115, 300, 112}, "TRANSACCIONES", to_string(salesCount), "Registros en Vector", ACCENT);
        drawCard({900, 115, (float)(GetScreenWidth() - 935), 112}, "STOCK EN ALMACÉN", to_string(stock), "Polimorfismo Activo", GREEN_CUSTOM);

        DrawRectangleRounded({260, 249, (float)(GetScreenWidth() - 295), (float)(GetScreenHeight() - 279)}, 0.04f, 10, PANEL);
        DrawText("Control de Clientes y Compradores (UNAP)", 290, 280, 18, WHITE);
        DrawText("Monitoreo de interacciones de los clientes en el sistema.", 290, 310, 13, MUTED);

        Rectangle r1 = {290, 360, 350, 50};
        Rectangle r2 = {290, 430, 350, 50};
        DrawButton(r1, "Ver Registro de Compras", Color{43,92,151,255}, hovered(r1));
        DrawButton(r2, "Gestionar Instancias (Inventario)", Color{44,104,100,255}, hovered(r2));

        if (clicked(r1)) pantallaAdmin = PantallaAdmin::Ventas;
        if (clicked(r2)) pantallaAdmin = PantallaAdmin::Inventario;
    }

    void drawAdminInventario() {
        drawHeader("Gestión de Inventario POO", "Control de objetos instanciados en memoria dinamica.", "ADMIN");
        auto& ps = tienda.getProductos();
        DrawRectangleRounded({260, 112, (float)(GetScreenWidth() - 295), (float)(GetScreenHeight() - 142)}, 0.04f, 10, PANEL);
        DrawText("LISTADO DE OBJETOS PRODUCTO", 285, 135, 14, CYAN);
        
        int i = 0;
        int maxH = GetScreenHeight() - 90;
        for (auto& up : ps) {
            Producto& p = *up;
            int y = 175 + i * 65;
            if (y > maxH) break;
            DrawTextFit(p.getNombre(), 285, y, 240, 14, WHITE);
            DrawText(p.categoria().c_str(), 540, y, 12, MUTED);
            DrawText(money(p.getPrecio()).c_str(), 700, y, 14, CYAN);
            DrawText(("Stock: " + to_string(p.getStock())).c_str(), 820, y, 13, p.getStock() > 3 ? GREEN_CUSTOM : RED_CUSTOM);
            
            Rectangle rInput = {910, (float)(y - 4), 60, 28};
            Rectangle btnSet = {978, (float)(y - 4), 85, 28};
            Rectangle btnDel = {1070, (float)(y - 4), 80, 28};

            bool active = (selectedProductId == p.getId());
            DrawRectangleRounded(rInput, 0.15f, 6, active ? Color{39,52,82,255} : PANEL2);
            
            string valDisp = active ? inputStockVal : to_string(p.getStock());
            DrawTextFit(valDisp, 918, y + 2, 50, 13, WHITE);

            if (clicked(rInput)) {
                selectedProductId = p.getId();
                inputStockVal = to_string(p.getStock());
            }

            if (active) handleTextInput(inputStockVal, true);

            DrawButton(btnSet, "Set Stock", Color{43, 92, 151, 255}, hovered(btnSet), 11);
            if (clicked(btnSet)) {
                if (!inputStockVal.empty()) {
                    p.setStock(atoi(inputStockVal.c_str()));
                    showToast("Stock actualizado", GREEN_CUSTOM);
                    selectedProductId = -1;
                }
            }

            DrawButton(btnDel, "Borrar", Color{110, 48, 62, 255}, hovered(btnDel), 11);
            if (clicked(btnDel)) {
                tienda.eliminarProducto(p.getId());
                showToast("Objeto destruido de la memoria", RED_CUSTOM);
                selectedProductId = -1;
                break;
            }

            DrawLine(285, y + 38, GetScreenWidth() - 35, y + 38, Color{37,47,70,255});
            i++;
        }
    }

    void drawAdminVentas() {
        drawHeader("Historial de Compras (Clientes)", "Registro detallado de transacciones.", "ADMIN");
        DrawRectangleRounded({260, 112, (float)(GetScreenWidth() - 295), (float)(GetScreenHeight() - 142)}, 0.04f, 10, PANEL);
        DrawText("TRANSACCIONES REGISTRADAS EN VECTOR", 285, 135, 14, CYAN);
        DrawText("CLIENTE / COMPRADOR", 285, 175, 11, MUTED);
        DrawText("CANTIDAD", 560, 175, 11, MUTED);
        DrawText("TOTAL", 740, 175, 11, MUTED);
        DrawText("SESIÓN", 940, 175, 11, MUTED);
        DrawLine(285, 195, (float)(GetScreenWidth() - 35), 195, Color{48,59,84,255});
        
        const auto& vs = tienda.getVentas();
        if (vs.empty()) {
            DrawText("Aún no se registran compras de clientes.", 300, 240, 15, MUTED);
            return;
        }
        int i = 0;
        int maxH = GetScreenHeight() - 90;
        for (auto it = vs.rbegin(); it != vs.rend(); ++it) {
            int y = 215 + i * 50;
            if (y > maxH) break;
            DrawTextFit(it->clienteNombre, 285, y, 240, 14, GREEN_CUSTOM);
            DrawText((to_string(it->unidades) + " unids").c_str(), 560, y, 13, WHITE);
            DrawText(money(it->total).c_str(), 740, y, 14, CYAN);
            DrawText(it->fecha.c_str(), 940, y, 13, MUTED);
            DrawLine(285, y + 32, (float)(GetScreenWidth() - 35), y + 32, Color{37,47,70,255});
            i++;
        }
    }

    void drawAdminPersonas() {
        drawHeader("Directorio Polimórfico de Personas", "Herencia: Cliente, Trabajador, Proveedor", "ADMIN");
        DrawRectangleRounded({260, 112, (float)(GetScreenWidth() - 295), (float)(GetScreenHeight() - 142)}, 0.04f, 10, PANEL);
        DrawText("INSTANCIAS EN VECTOR DE PERSONAS", 285, 135, 14, CYAN);
        
        int i = 0;
        int maxH = GetScreenHeight() - 90;
        for (const auto& p : tienda.getPersonas()) {
            int y = 180 + i * 50;
            if (y > maxH) break;
            DrawText(p->tipo().c_str(), 285, y, 13, CYAN);
            DrawTextFit(p->getNombre(), 450, y, 350, 14, WHITE);
            DrawText(p->getDni().c_str(), 850, y, 13, MUTED);
            DrawLine(285, y + 30, (float)(GetScreenWidth() - 35), y + 30, Color{37,47,70,255});
            i++;
        }
    }

    void drawProveedorCatalogo() {
        drawHeader("Catálogo de Suministros", "Supervisión de stock para abastecimiento.", "PROVEEDOR");
        auto& ps = tienda.getProductos();
        DrawRectangleRounded({260, 112, (float)(GetScreenWidth() - 295), (float)(GetScreenHeight() - 142)}, 0.04f, 10, PANEL);
        DrawText("ESTADO DE OBJETOS EN STOCK", 285, 135, 14, ORANGE_CUSTOM);

        int i = 0;
        int maxH = GetScreenHeight() - 90;
        for (auto& up : ps) {
            Producto& p = *up;
            int y = 180 + i * 60;
            if (y > maxH) break;
            DrawTextFit(p.getNombre(), 285, y, 300, 14, WHITE);
            DrawText(p.categoria().c_str(), 600, y, 12, MUTED);
            DrawText(("Stock: " + to_string(p.getStock())).c_str(), 850, y, 13, ORANGE_CUSTOM);
            DrawLine(285, y + 35, (float)(GetScreenWidth() - 35), y + 35, Color{37,47,70,255});
            i++;
        }
    }

    void drawProveedorSuministros() {
        drawHeader("Módulo de Reabastecimiento", "Actualización exacta de atributos de stock.", "PROVEEDOR");
        DrawRectangleRounded({260, 112, (float)(GetScreenWidth() - 295), (float)(GetScreenHeight() - 142)}, 0.04f, 10, PANEL);
        DrawText("MODIFICACIÓN DE ATRIBUTO 'stock'", 285, 135, 14, ORANGE_CUSTOM);

        auto& ps = tienda.getProductos();
        int i = 0;
        int maxH = GetScreenHeight() - 90;
        for (auto& up : ps) {
            Producto& p = *up;
            int y = 190 + i * 65;
            if (y > maxH) break;
            DrawTextFit(p.getNombre(), 285, y, 350, 14, WHITE);
            DrawText(("Stock: " + to_string(p.getStock())).c_str(), 650, y, 13, WHITE);

            Rectangle rInput = {760, (float)(y - 5), 100, 32};
            Rectangle btnSet = {880, (float)(y - 5), 140, 32};

            bool active = (selectedProductId == p.getId());
            DrawRectangleRounded(rInput, 0.15f, 6, active ? Color{39,52,82,255} : PANEL2);
            
            string valDisp = active ? inputStockVal : to_string(p.getStock());
            DrawTextFit(valDisp, 770, y + 2, 80, 13, WHITE);

            if (clicked(rInput)) {
                selectedProductId = p.getId();
                inputStockVal = to_string(p.getStock());
            }

            if (active) handleTextInput(inputStockVal, true);

            DrawButton(btnSet, "Actualizar Stock", Color{94, 75, 127, 255}, hovered(btnSet), 12);
            if (clicked(btnSet)) {
                if (!inputStockVal.empty()) {
                    p.setStock(atoi(inputStockVal.c_str()));
                    showToast("Atributo modificado con éxito", ORANGE_CUSTOM);
                    selectedProductId = -1;
                }
            }

            DrawLine(285, y + 40, (float)(GetScreenWidth() - 35), y + 40, Color{37,47,70,255});
            i++;
        }
    }

    void drawClienteProductos() {
        drawHeader("Tienda Virtual UNAP", "Cliente: " + clienteActualNombre, "CLIENTE");
        
        Rectangle searchR{260, 108, 330, 42};
        DrawRectangleRounded(searchR, 0.18f, 8, PANEL);
        DrawText("Buscar:", 274, 122, 12, MUTED);
        DrawTextFit(busqueda.empty() ? "Buscar componente..." : busqueda, 326, 121, 250, 14, busqueda.empty() ? MUTED : WHITE);
        if (clicked(searchR)) searchFocus = true;

        const char* cats[] = {"Todos", "Celulares", "Laptops", "PC Gamer", "PC Oficina"};
        float cx = 610;
        for (int i=0; i<5; i++) {
            float w = 90;
            Rectangle r{cx, 108, w, 42};
            bool active = categoriaActiva == cats[i];
            DrawButton(r, cats[i], active ? Color{35, 137, 107, 255} : PANEL, hovered(r), 12);
            if (clicked(r)) categoriaActiva = cats[i];
            cx += w + 7;
        }

        auto& ps = tienda.getProductos();
        int visible = 0;
        int sw = GetScreenWidth();
        int columns = (sw - 280) / 330;
        if (columns < 1) columns = 1;

        for (auto& up : ps) {
            Producto& p = *up;
            if (categoriaActiva != "Todos" && p.categoria() != categoriaActiva) { visible++; continue; }
            int col = visible % columns, row = visible / columns;
            float x = 260 + col * 330.0f;
            float y = 174 + row * 278.0f - scroll;

            if (y > 135 && y < (float)GetScreenHeight()) {
                Rectangle card{x, y, 310, 254};
                DrawRectangleRounded(card, 0.08f, 9, PANEL);
                DrawTextFit(p.getNombre(), (int)x+16, (int)y+18, 276, 16, WHITE);
                DrawText(p.categoria().c_str(), (int)x+16, (int)y+42, 12, GREEN_CUSTOM);
                DrawTextFit(p.getMarca() + " | " + p.especificacion(), (int)x+16, (int)y+65, 276, 11, MUTED);
                DrawText(money(p.getPrecio()).c_str(), (int)x+16, (int)y+120, 18, WHITE);
                DrawText(("Stock: " + to_string(p.getStock())).c_str(), (int)x+174, (int)y+124, 12, MUTED);

                Rectangle add{x+16, y+200, 278, 36};
                DrawButton(add, p.getStock() > 0 ? "Añadir al Carrito" : "Agotado", 
                           p.getStock() > 0 ? Color{35, 137, 107, 255} : Color{76, 54, 66, 255}, hovered(add), 13);
                if (clicked(add)) {
                    if (tienda.agregarAlCarrito(p.getId())) showToast("Objeto agregado al carrito", GREEN_CUSTOM);
                    else showToast("Stock insuficiente", RED_CUSTOM);
                }
            }
            visible++;
        }
    }

    void drawClienteCarrito() {
        drawHeader("Carrito de Compras POO", "Cliente: " + clienteActualNombre, "CLIENTE");
        int sw = GetScreenWidth();
        int sh = GetScreenHeight();
        
        Rectangle left{260, 112, (float)(sw - 610), (float)(sh - 142)};
        Rectangle right{(float)(sw - 335), 112, 300, (float)(sh - 142)};
        DrawRectangleRounded(left, 0.04f, 10, PANEL);
        DrawRectangleRounded(right, 0.04f, 10, PANEL);
        
        auto& cart = tienda.getCarrito();
        if (cart.empty()) {
            DrawText("El carrito está vacío.", 290, 150, 16, MUTED);
        } else {
            int row = 0;
            for (auto& item : cart) {
                Producto* p = tienda.buscarProducto(item.productoId);
                if (!p) continue;
                float y = 150 + row * 70;
                DrawTextFit(p->getNombre(), 285, (int)y, 250, 14, WHITE);
                DrawText(("Cant: " + to_string(item.cantidad)).c_str(), 560, (int)y, 13, CYAN);
                DrawText(money(p->getPrecio() * item.cantidad).c_str(), 680, (int)y, 14, GREEN_CUSTOM);
                row++;
            }
        }

        DrawText("TOTAL ACUMULADO", (int)right.x + 22, 140, 13, GREEN_CUSTOM);
        DrawText(money(tienda.totalCarrito()).c_str(), (int)right.x + 22, 165, 26, WHITE);

        Rectangle pay{(float)right.x + 22, (float)right.y + 128, 256, 52};
        DrawButton(pay, "CONFIRMAR TRANSACCIÓN", Color{35, 137, 107, 255}, hovered(pay), 15);
        if (clicked(pay)) {
            if (tienda.finalizarVenta(clienteActualNombre)) {
                showToast("¡Venta procesada y guardada en vector!", GREEN_CUSTOM);
            } else {
                showToast("Seleccione objetos antes de pagar", ORANGE_CUSTOM);
            }
        }
    }

public:
    App() { tienda.cargarDatosDemo(); }
    void run() {
        // Habilitar la opción para que la ventana se pueda agrandar y maximizar
        SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
        InitWindow(INIT_SCREEN_W, INIT_SCREEN_H, "UNAP Puno - POO");
        SetTargetFPS(60);

        while (!WindowShouldClose()) {
            float dt = GetFrameTime();
            bgPhase += dt;
            anim = min(1.0f, anim + dt * 3.8f);
            if (toastTimer > 0) toastTimer -= dt;

            BeginDrawing();
            drawBackground();

            int sw = GetScreenWidth();
            int sh = GetScreenHeight();

            if (rolActual == RolUsuario::None) {
                drawLoginScreen();
            } else {
                DrawRectangle(228, 0, sw - 228, sh, BG);
                
                rlPushMatrix();
                rlTranslatef(0, (1.0f - anim) * 18.0f, 0);

                if (rolActual == RolUsuario::Admin) {
                    drawSidebarAdmin();
                    switch (pantallaAdmin) {
                        case PantallaAdmin::Dashboard: drawAdminDashboard(); break;
                        case PantallaAdmin::Inventario: drawAdminInventario(); break;
                        case PantallaAdmin::Ventas: drawAdminVentas(); break;
                        case PantallaAdmin::Personas: drawAdminPersonas(); break;
                        case PantallaAdmin::AgregarProducto: drawFormNuevoProducto(RolUsuario::Admin); break;
                    }
                } else if (rolActual == RolUsuario::Proveedor) {
                    drawSidebarProveedor();
                    switch (pantallaProveedor) {
                        case PantallaProveedor::Catalogo: drawProveedorCatalogo(); break;
                        case PantallaProveedor::Suministros: drawProveedorSuministros(); break;
                        case PantallaProveedor::AgregarProducto: drawFormNuevoProducto(RolUsuario::Proveedor); break;
                    }
                } else if (rolActual == RolUsuario::Cliente) {
                    drawSidebarCliente();
                    switch (pantallaCliente) {
                        case PantallaCliente::Productos: drawClienteProductos(); break;
                        case PantallaCliente::Carrito: drawClienteCarrito(); break;
                    }
                }
                rlPopMatrix();
            }

            if (toastTimer > 0) {
                float alpha = ClampF(toastTimer / 0.25f, 0, 1);
                Rectangle tr{(float)sw / 2.0f - 180, (float)sh - 78, 360, 46};
                DrawRectangleRounded(tr, 0.25f, 10, Color{toastColor.r, toastColor.g, toastColor.b, (unsigned char)(235 * alpha)});
                DrawText(toast.c_str(), (int)(tr.x + 20), (int)(tr.y + 14), 14, WHITE);
            }
            EndDrawing();
        }
        CloseWindow();
    }
};

int main() {
    App app;
    app.run();
    return 0;
}