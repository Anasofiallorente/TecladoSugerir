#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

struct TrieNode {
    map<char, TrieNode*> children;
    bool isEndOfWord = false;
};

class TextPredictor {
    TrieNode* root = new TrieNode();
    void findSuggestions(TrieNode* node, string prefix, vector<string>& res) {
        if (node->isEndOfWord) res.push_back(prefix);
        
        for (auto const& [ch, child] : node->children) {
            if (res.size() >= 10) return; 
            findSuggestions(child, prefix + ch, res);
        }
    }
public:
    void insert(string word) {
        TrieNode* curr = root;
        for (char ch : word) {
            curr = (curr->children.find(ch) == curr->children.end()) ? 
                   (curr->children[ch] = new TrieNode()) : curr->children[ch];
        }
        curr->isEndOfWord = true;
    }
    vector<string> getPredictions(string prefix) {
        if (prefix.empty()) return {};
        TrieNode* curr = root;
        for (char ch : prefix) {
            if (curr->children.find(ch) == curr->children.end()) return {};
            curr = curr->children[ch];
        }
        vector<string> res;
        findSuggestions(curr, prefix, res);
        return res;
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Sistema de Prediccion Pro");
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) return -1;

    TextPredictor predictor;

   
    vector<string> bigDictionary = {
        "tecnologia", "teclado", "texto", "tecnico", "telefonia", "telescopio", "teoria", "tematica",
        "sociedad", "sistema", "surgimiento", "separacion", "software", "sociologia", "solidaridad",
        "desigualdad", "desarrollo", "derechos", "democracia", "definicion", "delimitacion", "desafio",
        "inteligencia", "internet", "introduccion", "informacion", "informatica", "ingenieria", "indiscriminado",
        "computadora", "codigo", "contexto", "conector", "consecuencia", "clara", "comprension",
        "algoritmo", "aplicacion", "archivo", "analisis", "aprendizaje", "automatizacion",
        "beneficio", "brecha", "bienestar", "busqueda", "binario",
        "ciencia", "cientifico", "comunicacion", "conocimiento", "cultura", "critica",
        "digital", "dispositivo", "dinamica", "datos", "diseño", "debate",
        "ensayo", "escritura", "estructura", "especifico", "estrategia", "estudio",
        "globalizacion", "generacion", "gestion", "grafico", "guia",
        "herramienta", "historia", "habilidad", "hipotesis", "humanidad",
        "implementacion", "impacto", "importancia", "innovacion", "inclusion", "investigacion",
        "lectura", "lenguaje", "logica", "linea", "limitacion", "localizacion",
        "maquina", "metodo", "modernidad", "mundo", "modelo", "mecanismo",
        "novedad", "norma", "nodo", "naturaleza", "noticia", "nivel",
        "objetivo", "opinion", "organizacion", "ordenador", "operacion", "oportunidad",
        "problematica", "parrafo", "planificacion", "practica", "proceso", "progreso", "programa",
        "redes", "realidad", "recursos", "relacion", "relevancia", "resultado", "revolucion",
        "tesis", "trabajo", "transformacion", "tendencia", "transmision", "tareas",
        "usuario", "utilidad", "urbanizacion", "universo", "urgencia", "ubicacion",
        "virtual", "vision", "valor", "ventaja", "vinculo", "variable", "velocidad"
    };

    for (const string& w : bigDictionary) predictor.insert(w);

    string currentInput = "";
    sf::Text inputText("Escribe: ", font, 35);
    inputText.setPosition(40, 40);
    inputText.setFillColor(sf::Color::White);

    sf::Text suggestionDisplay("", font, 22);
    suggestionDisplay.setPosition(60, 160);
    suggestionDisplay.setFillColor(sf::Color::Green); 

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == 8) { if (!currentInput.empty()) currentInput.pop_back(); }
                else if (event.text.unicode < 128 && event.text.unicode > 31) {
                    currentInput += static_cast<char>(event.text.unicode);
                }
                inputText.setString("Escribiendo: " + currentInput);
                vector<string> suggestions = predictor.getPredictions(currentInput);
                string textToDisplay = "Sugerencias encontradas:\n\n";
                for (const string& s : suggestions) textToDisplay += "- " + s + "\n";
                suggestionDisplay.setString(textToDisplay);
            }
        }
        window.clear(sf::Color(20, 20, 25));
        window.draw(inputText);
        window.draw(suggestionDisplay);
        window.display();
    }
    return 0;
}