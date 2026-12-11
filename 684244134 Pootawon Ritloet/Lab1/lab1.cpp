#include <iostream>
#include <iomanip>
#include <initializer_list>
#include <string>
#include <vector>
#include <functional>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

void section(const string& title) {
    cout << "\n=== " << title << " ===\n";
}

// Activity 1: all fundamental connectives for two variables.
void activity1() {
    section("Activity 1 - Fundamental Connectives");
    for (const char* h : {"p", "q", "!p", "!q", "AND", "OR", "XOR",
                          "p->q", "p<->q", "NAND", "NOR"})
        cout << setw(8) << h;
    cout << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool v : {p, q, !p, !q, p && q, p || q, p != q,
                           implies(p, q), p == q, !(p && q), !(p || q)})
                cout << setw(8) << tf(v);
            cout << '\n';
        }
    }
}

// Activity 2: conditional, converse, inverse, and contrapositive.
void activity2() {
    section("Activity 2 - Conditional Variants");
    cout << setw(3) << "p" << setw(3) << "q"
         << setw(12) << "p->q"
         << setw(12) << "converse"
         << setw(12) << "inverse"
         << setw(18) << "contrapositive" << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            cout << setw(3) << tf(p) << setw(3) << tf(q)
                 << setw(12) << tf(implies(p, q))          // p -> q
                 << setw(12) << tf(implies(q, p))          // q -> p
                 << setw(12) << tf(implies(!p, !q))        // !p -> !q
                 << setw(18) << tf(implies(!q, !p))        // !q -> !p
                 << '\n';
        }
    }
}

// Activity 3: compound propositions with three variables.
void activity3() {
    section("Activity 3 - Compound Propositions");
    cout << "p q r | p AND q | NOT r | (p AND q) OR NOT r | (p AND q) -> r\n";

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                     << tf(p && q) << " | " << tf(!r) << " | "
                     << tf((p && q) || !r) << " | "
                     << tf(implies(p && q, r)) << '\n';
            }
        }
    }
}

// Activity 4: verify logical equivalences over all eight assignments.
void activity4() {
    section("Activity 4 - Logical Equivalences");

    struct Law {
        string name;
        function<bool(bool, bool, bool)> lhs;
        function<bool(bool, bool, bool)> rhs;
    };

    vector<Law> laws = {
        {"Identity (AND)",          [](bool p, bool,   bool) { return p && true; },  [](bool p, bool,   bool) { return p; }},
        {"Identity (OR)",           [](bool p, bool,   bool) { return p || false; }, [](bool p, bool,   bool) { return p; }},
        {"Domination (OR)",         [](bool p, bool,   bool) { return p || true; },  [](bool,   bool,   bool) { return true; }},
        {"Domination (AND)",        [](bool p, bool,   bool) { return p && false; }, [](bool,   bool,   bool) { return false; }},
        {"Idempotent (AND)",        [](bool p, bool,   bool) { return p && p; },     [](bool p, bool,   bool) { return p; }},
        {"Idempotent (OR)",         [](bool p, bool,   bool) { return p || p; },     [](bool p, bool,   bool) { return p; }},
        {"Double negation",         [](bool p, bool,   bool) { return !!p; },        [](bool p, bool,   bool) { return p; }},
        {"Commutative (AND)",       [](bool p, bool q, bool) { return p && q; },     [](bool p, bool q, bool) { return q && p; }},
        {"Commutative (OR)",        [](bool p, bool q, bool) { return p || q; },     [](bool p, bool q, bool) { return q || p; }},
        {"Associative (AND)",       [](bool p, bool q, bool r) { return (p && q) && r; }, [](bool p, bool q, bool r) { return p && (q && r); }},
        {"Associative (OR)",        [](bool p, bool q, bool r) { return (p || q) || r; }, [](bool p, bool q, bool r) { return p || (q || r); }},
        {"Distributive AND over OR",[](bool p, bool q, bool r) { return p && (q || r); }, [](bool p, bool q, bool r) { return (p && q) || (p && r); }},
        {"Distributive OR over AND",[](bool p, bool q, bool r) { return p || (q && r); }, [](bool p, bool q, bool r) { return (p || q) && (p || r); }},
        {"De Morgan (AND)",         [](bool p, bool q, bool) { return !(p && q); }, [](bool p, bool q, bool) { return !p || !q; }},
        {"De Morgan (OR)",          [](bool p, bool q, bool) { return !(p || q); }, [](bool p, bool q, bool) { return !p && !q; }},
        {"Absorption (OR)",         [](bool p, bool q, bool) { return p || (p && q); }, [](bool p, bool, bool) { return p; }},
        {"Absorption (AND)",        [](bool p, bool q, bool) { return p && (p || q); }, [](bool p, bool, bool) { return p; }},
        {"Negation (OR)",           [](bool p, bool,   bool) { return p || !p; },   [](bool,   bool,   bool) { return true; }},
        {"Negation (AND)",          [](bool p, bool,   bool) { return p && !p; },   [](bool,   bool,   bool) { return false; }},
        {"Implication",             [](bool p, bool q, bool) { return implies(p, q); }, [](bool p, bool q, bool) { return !p || q; }},
        {"Negated implication",     [](bool p, bool q, bool) { return !implies(p, q); }, [](bool p, bool q, bool) { return p && !q; }},
        {"Contraposition",          [](bool p, bool q, bool) { return implies(p, q); }, [](bool p, bool q, bool) { return implies(!q, !p); }},
        {"Biconditional (implication)", [](bool p, bool q, bool) { return p == q; }, [](bool p, bool q, bool) { return implies(p, q) && implies(q, p); }},
        {"Biconditional (AND/OR)",  [](bool p, bool q, bool) { return p == q; }, [](bool p, bool q, bool) { return (p && q) || (!p && !q); }},
        {"XOR (OR/NAND)",           [](bool p, bool q, bool) { return p != q; }, [](bool p, bool q, bool) { return (p || q) && !(p && q); }},
        {"XOR (NOT biconditional)", [](bool p, bool q, bool) { return p != q; }, [](bool p, bool q, bool) { return !(p == q); }},
    };

    cout << left << setw(30) << "Law" << "Result\n";
    cout << string(38, '-') << '\n';

    bool allEquivalent = true;
    for (const Law& law : laws) {
        bool equivalent = true;
        for (bool p : {true, false})
            for (bool q : {true, false})
                for (bool r : {true, false})
                    if (law.lhs(p, q, r) != law.rhs(p, q, r))
                        equivalent = false;

        cout << setw(30) << law.name
             << (equivalent ? "PASS (equivalent)" : "FAIL") << '\n';
        allEquivalent = allEquivalent && equivalent;
    }

    cout << "\nAll laws hold: " << boolalpha << allEquivalent << '\n';
}

// Activity 5: classify a proposition as tautology, contradiction, or contingency.
void activity5() {
    section("Activity 5 - Classification");

    struct Proposition {
        string name;
        function<bool(bool, bool)> value;
    };

    vector<Proposition> propositions = {
        {"p || !p",       [](bool p, bool) { return p || !p; }},
        {"p && !p",       [](bool p, bool) { return p && !p; }},
        {"p && q",        [](bool p, bool q) { return p && q; }},
    };

    cout << left << setw(14) << "Proposition" << setw(14) << "Class" << "Rows\n";
    cout << string(40, '-') << '\n';

    for (const Proposition& prop : propositions) {
        bool anyTrue = false;
        bool anyFalse = false;
        int rows = 0;

        for (bool p : {true, false}) {
            for (bool q : {true, false}) {
                bool value = prop.value(p, q);
                anyTrue = anyTrue || value;
                anyFalse = anyFalse || !value;
                ++rows;
            }
        }

        string classification = anyTrue && anyFalse ? "Contingency"
                              : anyTrue              ? "Tautology"
                                                     : "Contradiction";
        cout << setw(14) << prop.name << setw(14) << classification
             << rows << " assignments\n";
    }
}

int main() {
    activity1();
    activity2();
    activity3();
    activity4();
    activity5();

    cout << "\nDone.\n";
    return 0;
}
