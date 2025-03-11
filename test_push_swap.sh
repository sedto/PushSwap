#!/bin/bash

# Couleurs pour les sorties
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Vérifie si le programme existe
if [ ! -f "./push_swap" ]; then
    echo -e "${RED}Le programme push_swap n'existe pas dans le répertoire courant${NC}"
    exit 1
fi

# Vérifie si le checker existe
if [ -f "./checker_linux" ]; then
    CHECKER="./checker_linux"
elif [ -f "./checker_Mac" ]; then
    CHECKER="./checker_Mac"
else
    echo -e "${YELLOW}Attention: Aucun checker trouvé, certains tests seront limités${NC}"
    CHECKER=""
fi

# S'assure que les exécutables sont... exécutables
chmod +x ./push_swap
[ -n "$CHECKER" ] && chmod +x $CHECKER

# Fonction pour tester les erreurs
test_error_cases() {
    echo -e "${BLUE}=== TESTS DE GESTION DES ERREURS ===${NC}"
    
    echo -n "Test avec argument non numérique: "
    output=$(./push_swap "abc" 2 3 2>&1)
    if [ "$output" = "Error" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"Error\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec argument contenant des caractères non numériques: "
    output=$(./push_swap 1 2a 3 2>&1)
    if [ "$output" = "Error" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"Error\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec doublons: "
    output=$(./push_swap 1 2 3 2 2>&1)
    if [ "$output" = "Error" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"Error\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec valeur > INT_MAX: "
    output=$(./push_swap 1 2 2147483648 2>&1)
    if [ "$output" = "Error" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"Error\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec valeur < INT_MIN: "
    output=$(./push_swap 1 -2147483649 3 2>&1)
    if [ "$output" = "Error" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"Error\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec un très grand nombre: "
    output=$(./push_swap 99999999999999999999 2>&1)
    if [ "$output" = "Error" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"Error\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec une chaîne vide: "
    output=$(./push_swap "" 2>&1)
    if [ "$output" = "Error" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"Error\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec aucun argument: "
    output=$(./push_swap 2>&1)
    if [ -z "$output" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec format étrange ('  42'): "
    output=$(./push_swap "  42" 2>&1)
    if [ -z "$output" ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: \"\", Reçu: \"$output\"${NC}"
    fi
    
    echo -n "Test avec INT_MIN et INT_MAX: "
    output=$(./push_swap -2147483648 2147483647 2>&1 | wc -l)
    if [ "$output" -gt 0 ]; then
        echo -e "${GREEN}OK (Généré $output instructions)${NC}"
    else
        echo -e "${RED}ÉCHEC${NC}"
    fi
}

# Fonction pour tester les cas d'identité (liste déjà triée)
test_identity_cases() {
    echo -e "${BLUE}=== TESTS DE LISTES DÉJÀ TRIÉES ===${NC}"
    
    echo -n "Test avec un seul nombre: "
    output=$(./push_swap 42 2>&1 | wc -l)
    if [ "$output" -eq 0 ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: 0 instructions, Reçu: $output${NC}"
    fi
    
    echo -n "Test avec liste courte triée: "
    output=$(./push_swap 0 1 2 3 2>&1 | wc -l)
    if [ "$output" -eq 0 ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: 0 instructions, Reçu: $output${NC}"
    fi
    
    echo -n "Test avec liste longue triée: "
    output=$(./push_swap 0 1 2 3 4 5 6 7 8 9 2>&1 | wc -l)
    if [ "$output" -eq 0 ]; then
        echo -e "${GREEN}OK${NC}"
    else
        echo -e "${RED}ÉCHEC - Attendu: 0 instructions, Reçu: $output${NC}"
    fi
    
    echo -n "Test avec liste triée en ordre décroissant: "
    output=$(./push_swap 9 8 7 6 5 4 3 2 1 0 2>&1 | wc -l)
    if [ "$output" -gt 0 ]; then
        echo -e "${GREEN}OK (Généré $output instructions)${NC}"
    else
        echo -e "${RED}ÉCHEC - Aucune instruction générée pour une liste non triée${NC}"
    fi
}

# Fonction pour tester les petits cas
test_small_cases() {
    echo -e "${BLUE}=== TESTS DE PETITES LISTES ===${NC}"
    
    echo -n "Test avec 2 1 0: "
    ARG="2 1 0"
    nb_instructions=$(./push_swap $ARG 2>&1 | wc -l)
    
    if [ -n "$CHECKER" ]; then
        result=$(./push_swap $ARG 2>&1 | $CHECKER $ARG 2>&1)
        if [ "$result" = "OK" ] && [ "$nb_instructions" -le 3 ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - Résultat: $result, $nb_instructions instructions (max: 3)${NC}"
        fi
    else
        if [ "$nb_instructions" -le 3 ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - $nb_instructions instructions (max: 3)${NC}"
        fi
    fi
    
    echo -n "Test avec 1 5 2 4 3: "
    ARG="1 5 2 4 3"
    nb_instructions=$(./push_swap $ARG 2>&1 | wc -l)
    
    if [ -n "$CHECKER" ]; then
        result=$(./push_swap $ARG 2>&1 | $CHECKER $ARG 2>&1)
        if [ "$result" = "OK" ] && [ "$nb_instructions" -le 12 ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - Résultat: $result, $nb_instructions instructions (max: 12)${NC}"
        fi
    else
        if [ "$nb_instructions" -le 12 ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - $nb_instructions instructions (max: 12)${NC}"
        fi
    fi
    
    # Test avec 5 valeurs aléatoires
    echo -n "Test avec 5 valeurs aléatoires: "
    ARG=$(shuf -i 1-100 -n 5 | tr '\n' ' ')
    nb_instructions=$(./push_swap $ARG 2>&1 | wc -l)
    
    if [ -n "$CHECKER" ]; then
        result=$(./push_swap $ARG 2>&1 | $CHECKER $ARG 2>&1)
        if [ "$result" = "OK" ] && [ "$nb_instructions" -le 12 ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - Résultat: $result, $nb_instructions instructions (max: 12)${NC}"
        fi
    else
        if [ "$nb_instructions" -le 12 ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - $nb_instructions instructions (max: 12)${NC}"
        fi
    fi
}

# Fonction pour tester les performances
test_performance() {
    echo -e "${BLUE}=== TESTS DE PERFORMANCE ===${NC}"
    
    # Test avec 100 nombres
    echo "Test avec 100 nombres aléatoires:"
    total=0
    runs=3
    for i in $(seq 1 $runs); do
        ARG=$(shuf -i 1-1000 -n 100 | tr '\n' ' ')
        nb_instructions=$(./push_swap $ARG 2>&1 | wc -l)
        total=$((total + nb_instructions))
        
        if [ -n "$CHECKER" ]; then
            result=$(./push_swap $ARG 2>&1 | $CHECKER $ARG 2>&1)
            if [ "$result" = "OK" ]; then
                status="OK"
            else
                status="ÉCHEC"
            fi
            echo -e "  Run $i: ${YELLOW}$nb_instructions${NC} instructions - Résultat: $status"
        else
            echo -e "  Run $i: ${YELLOW}$nb_instructions${NC} instructions"
        fi
    done
    
    avg=$((total / runs))
    echo -e "  Moyenne: ${YELLOW}$avg${NC} instructions"
    
    if [ $avg -lt 700 ]; then
        echo -e "  ${GREEN}Excellent! (5 points)${NC}"
    elif [ $avg -lt 900 ]; then
        echo -e "  ${GREEN}Très bon! (4 points)${NC}"
    elif [ $avg -lt 1100 ]; then
        echo -e "  ${GREEN}Bon! (3 points)${NC}"
    elif [ $avg -lt 1300 ]; then
        echo -e "  ${YELLOW}Moyen (2 points)${NC}"
    elif [ $avg -lt 1500 ]; then
        echo -e "  ${YELLOW}Passable (1 point)${NC}"
    else
        echo -e "  ${RED}Trop d'instructions (0 point)${NC}"
    fi
    
    # Test avec 500 nombres
    echo -e "\nTest avec 500 nombres aléatoires:"
    total=0
    runs=2
    for i in $(seq 1 $runs); do
        ARG=$(shuf -i 1-5000 -n 500 | tr '\n' ' ')
        nb_instructions=$(./push_swap $ARG 2>&1 | wc -l)
        total=$((total + nb_instructions))
        
        if [ -n "$CHECKER" ]; then
            result=$(./push_swap $ARG 2>&1 | $CHECKER $ARG 2>&1)
            if [ "$result" = "OK" ]; then
                status="OK"
            else
                status="ÉCHEC"
            fi
            echo -e "  Run $i: ${YELLOW}$nb_instructions${NC} instructions - Résultat: $status"
        else
            echo -e "  Run $i: ${YELLOW}$nb_instructions${NC} instructions"
        fi
    done
    
    avg=$((total / runs))
    echo -e "  Moyenne: ${YELLOW}$avg${NC} instructions"
    
    if [ $avg -lt 5500 ]; then
        echo -e "  ${GREEN}Excellent! (5 points)${NC}"
    elif [ $avg -lt 7000 ]; then
        echo -e "  ${GREEN}Très bon! (4 points)${NC}"
    elif [ $avg -lt 8500 ]; then
        echo -e "  ${GREEN}Bon! (3 points)${NC}"
    elif [ $avg -lt 10000 ]; then
        echo -e "  ${YELLOW}Moyen (2 points)${NC}"
    elif [ $avg -lt 11500 ]; then
        echo -e "  ${YELLOW}Passable (1 point)${NC}"
    else
        echo -e "  ${RED}Trop d'instructions (0 point)${NC}"
    fi
}

# Fonction pour tester les cas spéciaux
test_special_cases() {
    echo -e "${BLUE}=== TESTS DE CAS SPÉCIAUX ===${NC}"
    
    echo -n "Test avec alternance positif/négatif: "
    ARG="1 -1 2 -2 3 -3"
    nb_instructions=$(./push_swap $ARG 2>&1 | wc -l)
    
    if [ -n "$CHECKER" ]; then
        result=$(./push_swap $ARG 2>&1 | $CHECKER $ARG 2>&1)
        if [ "$result" = "OK" ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - Résultat: $result${NC}"
        fi
    else
        echo -e "${YELLOW}Généré $nb_instructions instructions${NC}"
    fi
    
    echo -n "Test avec nombres consécutifs en désordre: "
    ARG="5 3 1 2 4"
    nb_instructions=$(./push_swap $ARG 2>&1 | wc -l)
    
    if [ -n "$CHECKER" ]; then
        result=$(./push_swap $ARG 2>&1 | $CHECKER $ARG 2>&1)
        if [ "$result" = "OK" ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - Résultat: $result${NC}"
        fi
    else
        echo -e "${YELLOW}Généré $nb_instructions instructions${NC}"
    fi
    
    echo -n "Test avec liste presque triée: "
    ARG="1 2 3 5 4 6 7 8"
    nb_instructions=$(./push_swap $ARG 2>&1 | wc -l)
    
    if [ -n "$CHECKER" ]; then
        result=$(./push_swap $ARG 2>&1 | $CHECKER $ARG 2>&1)
        if [ "$result" = "OK" ]; then
            echo -e "${GREEN}OK ($nb_instructions instructions)${NC}"
        else
            echo -e "${RED}ÉCHEC - Résultat: $result${NC}"
        fi
    else
        echo -e "${YELLOW}Généré $nb_instructions instructions${NC}"
    fi
}

# Fonction pour tester les fuites mémoire
test_memory_leaks() {
    if ! command -v valgrind &> /dev/null; then
        echo -e "${RED}Valgrind n'est pas installé, impossible de tester les fuites mémoire${NC}"
        return
    fi
    
    echo -e "${BLUE}=== TESTS DE FUITES MÉMOIRE ===${NC}"
    
    echo -e "Test avec liste simple:"
    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap 3 1 2 2>&1 | grep -E "definitely lost|indirectly lost|ERROR SUMMARY"
    
    echo -e "\nTest avec cas d'erreur - non numérique:"
    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap abc 2 3 2>&1 | grep -E "definitely lost|indirectly lost|ERROR SUMMARY"
    
    echo -e "\nTest avec cas d'erreur - doublon:"
    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap 1 2 1 2>&1 | grep -E "definitely lost|indirectly lost|ERROR SUMMARY"
    
    echo -e "\nTest avec cas d'erreur - dépassement INT_MAX:"
    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap 2147483648 2>&1 | grep -E "definitely lost|indirectly lost|ERROR SUMMARY"
    
    echo -e "\nTest avec grand nombre:"
    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap 9999999999 2>&1 | grep -E "definitely lost|indirectly lost|ERROR SUMMARY"
    
    echo -e "\nTest avec liste moyenne (10 nombres):"
    ARG=$(shuf -i 1-100 -n 10 | tr '\n' ' ')
    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./push_swap $ARG 2>&1 | grep -E "definitely lost|indirectly lost|ERROR SUMMARY"
}

# Exécution des tests
echo -e "${YELLOW}===== DÉBUT DES TESTS POUR PUSH_SWAP =====${NC}"
test_error_cases
echo ""
test_identity_cases
echo ""
test_small_cases
echo ""
test_performance
echo ""
test_special_cases
echo ""
test_memory_leaks
echo -e "${YELLOW}===== FIN DES TESTS =====${NC}"