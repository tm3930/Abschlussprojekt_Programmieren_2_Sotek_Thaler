// Header Datei für den Optimizer: wirft nach und nach die unwichtigsten Knoten aus dem Mesh

#pragma once //verhindert, dass der Header mehrfach eingebunden wird

#include "mesh.h"
#include "solver.h"

class Optimizer{
    private:
        // wie viel % der Masse pro Schritt weg soll
        double _optimize_rate = 0.05;

        // Zähler wie viele Durchläufe die Optimierung hat
        int _iteration = 0;

        // größte Verschiebung im aktuellen Schritt
        double _max_displacement = 0.0;

        // Start Verschiebung als Referenz (Kontrolle für realistische Werte)
        double _initial_max_u = 0.0;
        
        Solver _solver;
        
        // speichert das letzte Ergebnis vom Solver
        ComputeVector _last_u; 
        
        // Kontrolle ob das Netz noch zusammenhängt, mithilfe von BFS
        bool is_structure_valid(const TopMesh& mesh, int ignore_node_id = -1) const;
    
    public:
        Optimizer() = default;
        Optimizer(double optimize_rate);

        // Getter:
        double get_optimize_rate() const { return _optimize_rate; }
        int get_iteration() const { return _iteration; }
        double get_max_displacement() const { return _max_displacement; }
        const ComputeVector& get_displacements() const { return _last_u; }

        // Setter:
        void set_optimize_rate(double optimize_rate);

        // Setzt Zähler und gespeicherte Werte wieder auf 0
        void reset();

        // Löst das Mesh und berechnet danach die Energien & max. Verschiebung
        void evaluate(TopMesh& mesh);

        // Rechnet für jede Feder die Dehnungsenergie aus und verteilt sie auf die Knoten
        void calculate_spring_energy(TopMesh& mesh, const ComputeVector& u) const;

        // Macht einen einzelnen Optimierungsschritt (Knoten löschen & checken ob er stabil ist)
        bool optimize_step(TopMesh& mesh, int target_mass);

        // Startet die ganze Optimierungsschleife bis zur Zielmasse
        void optimize_mesh(TopMesh& mesh, double mass_reduction_factor);
};
