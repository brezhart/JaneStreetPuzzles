// #pragma GCC optimization ("O3")
// #pragma GCC optimization ("unroll-loops")
// #pragma GCC optimize("Ofast")
// #pragma GCC target("avx,avx2,fma")
// #include "bits/stdc++.h"

#include <vector>
#include <algorithm>
#include <unordered_map>
#include <random>
#include <iostream>
#include <assert.h>
#include <chrono>


using namespace std;
mt19937 rnd(42);
// DEBUG //
#define dbg(x)        cout <<  "Line " << __LINE__ << ": " << #x << " = " << x << endl;
#define vec_dbg(v) cout <<  "Line " << __LINE__ << ": " << \
#v << " = "; cout << "["; for(int i = 0; i < v.size(); i++) cout << v[i] << " "; cout << "]"<< endl;
#define matrix_dbg(v) cout <<  "Line " << __LINE__ << ": " << \
#v << " = \n";\
for(int i = 0; i < v.size(); i++) { \
    cout << i <<  ": [";\
    for (int g = 0; g < v[i].size(); g++) {\
        cout << v[i][g] << " ";\
    }\
    cout << "]\n";\
} cout << endl;
#define arr_dbg(a)    cout <<  "Line " << __LINE__ << ": " << #a << " = "; for(int i = 0; i < sizeof(a)/sizeof(a[0]); i++) cout << a[i] << ", "; cout << endl;

#define all(x) (x).begin(), (x).end()
#define uid(a, b) uniform_int_distribution<int>(a, b)(rng)
#define pb push_back


#define ld long double
// #define int long long

#define F first
#define S second
#define Y second
#define X first

#define vi vector<int>
#define matrix vector<vi>
#define pii pair<int,int>

// #define endl "\n"
const int inf = numeric_limits<int>::max();
const ld infLd = numeric_limits<ld>::max();
const int MOD = 1000000007;
const int gayMOD = 998244353;
const int sz = 31;
const ld PI = 3.14159265358979323846;

int alot = 1e18;



vector<vector<int>> coloring = {
    {0, 0, 0, 0, 0, 1, 1, 1},
    {2, 2, 2, 3, 3, 4, 4, 1},
    {2, 5, 2, 3, 3, 3, 4, 1},
    {6, 5, 5, 7, 7, 8, 4, 4},
    {6, 6, 5, 7, 7, 8, 8, 9},
    {6, 10, 5, 11, 8, 8, 12, 9},
    {6, 10, 11, 11, 11, 12, 12, 9},
    {10, 10, 10, 11, 12, 12, 9, 9}
};

// 2. region -> list of {x, y} cells
vector<vector<pair<int,int>>> coloring_regions = {
    /* 0  */ {{0,0},{0,1},{0,2},{0,3},{0,4}},
    /* 1  */ {{0,5},{0,6},{0,7},{1,7},{2,7}},
    /* 2  */ {{1,0},{1,1},{1,2},{2,0},{2,2}},
    /* 3  */ {{1,3},{1,4},{2,3},{2,4},{2,5}},
    /* 4  */ {{1,5},{1,6},{2,6},{3,6},{3,7}},
    /* 5  */ {{2,1},{3,1},{3,2},{4,2},{5,2}},
    /* 6  */ {{3,0},{4,0},{4,1},{5,0},{6,0}},
    /* 7  */ {{3,3},{3,4},{4,3},{4,4}},
    /* 8  */ {{3,5},{4,5},{4,6},{5,4},{5,5}},
    /* 9  */ {{4,7},{5,7},{6,7},{7,6},{7,7}},
    /* 10 */ {{5,1},{6,1},{7,0},{7,1},{7,2}},
    /* 11 */ {{5,3},{6,2},{6,3},{6,4},{7,3}},
    /* 12 */ {{5,6},{6,5},{6,6},{7,4},{7,5}}
};

std::unordered_map<int, pair<int,int>> numerated_cells = {
    {37,   {0, 5}},
    {1100, {0, 7}},
    {23,   {2, 3}},
    {138,  {2, 5}},
    {528,  {3, 0}},
    {449,  {4, 1}},
    {16,   {4, 4}},
    {750,  {5, 1}},
    {88,   {5, 3}},
    {272,  {5, 5}},
    {1,    {5, 6}},
    {0,    {7, 0}}
};

struct state{
    vector<vector<bool>> visited;
    vector<vector<bool>> is_tower;
    std::pair<int,int> pos{};
    int moves_made;
    int current_number = 0;

    state() {
        visited.resize(8, vector<bool>(8, false));
        is_tower.resize(8, vector<bool>(8, false));
    };

};

const std::vector<std::pair<int,int>> knights_moves{
            { 2, 1}, {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
            { 1, -2}, { 1, 2}, { 2, -1}
};
const std::vector<std::pair<int,int>> j2_moves{
            {-2, 0}, {0, -2}, {2, 0}, {0, 2}
};

std::vector<std::vector<int>> number_on_cell = {
    {-1,   -1,  -1,  -1,  -1,   37,  -1, 1100},
    {-1,   -1,  -1,  -1,  -1,   -1,  -1,   -1},
    {-1,   -1,  -1,  23,  -1,  138,  -1,   -1},
    {528,  -1,  -1,  -1,  -1,   -1,  -1,   -1},
    {-1,  449,  -1,  -1,  16,   -1,  -1,   -1},
    {-1,  750,  -1,  88,  -1,  272,   1,   -1},
    {-1,   -1,  -1,  -1,  -1,   -1,  -1,   -1},
    {0,    -1,  -1,  -1,  -1,   -1,  -1,   -1}
};


void ThreeDfs(const state& last_state, std::vector<state>& state_stack, const string& seq, int i, const std::pair<int,int>& target_pos, std::vector<std::vector<state>>& res, size_t jmp_n){
    if (i == jmp_n) {
        if (last_state.pos == target_pos) {
            res.push_back(state_stack);
        }
        return;
    }


    auto& moves = seq[i] == '+' ? knights_moves : j2_moves;
    bool should_be_tower = (int)last_state.is_tower[last_state.pos.first][last_state.pos.second] - (seq[i] == '/') + (seq[i] == '*');

    for (const auto& move : moves) {
        std::pair<int,int> n_pos{last_state.pos.first + move.first, last_state.pos.second + move.second};
        if (n_pos.first < 0 || n_pos.first >= 8 || n_pos.second < 0 || n_pos.second >= 8) continue;
        if (last_state.visited[n_pos.first][n_pos.second]) continue;
        if (number_on_cell[n_pos.first][n_pos.second] != -1 and i != (jmp_n - 1)) continue;
        bool possible = true;
        if (should_be_tower) {
            for (const auto& cell_in_region: coloring_regions[coloring[n_pos.first][n_pos.second]]) {
                if (last_state.is_tower[cell_in_region.first][cell_in_region.second]) {
                    possible = false;
                }
            }
        }
        if (!possible) continue;

        // for (int g = 0; g < i+1; g++) {
        //     std::cout << "_";
        // }
        // std::cout << "(" << n_pos.first << ", " << n_pos.second << ")" << std::endl;

        state new_state = last_state;
        new_state.pos = n_pos;
        new_state.is_tower[n_pos.first][n_pos.second] = should_be_tower;
        new_state.visited[n_pos.first][n_pos.second] = true;
        new_state.moves_made++;
        {
            switch (seq[i]) {
                case '*':
                    new_state.current_number *= new_state.moves_made;
                    break;
                case '/':
                    // should be always good, checked prior to that;
                    new_state.current_number /= new_state.moves_made;
                    break;
                case '+':
                    new_state.current_number += new_state.moves_made;
                    break;
            }
        }
        state_stack.push_back(new_state);
        ThreeDfs(new_state, state_stack, seq, i + 1, target_pos, res, jmp_n);
        state_stack.pop_back();
    }
}


std::vector<std::vector<state>> findThreeWayJumps(const state& start_state, const std::pair<int,int>& target, const string& seq, int jmp_n){
    std::vector<std::vector<state>> result;
    std::vector<state> stack{};
    ThreeDfs(start_state, stack, seq, 0, target, result, jmp_n);

    return result;
}

const std::vector<std::string> all_possible_move_seq {
    "+++",
    "*++",
    "+*+",
    "++*",
    "/++",
    "+/+",
    "++/",
    "*/+",
    "*/*",
    "/*/",
    "*+/"
};

std::vector<std::vector<std::vector<string>>> pos_move_seq;


std::vector<std::string> ProduceAllCombs(int init_height, int len) {
    int mx = 1;
    for (size_t i = 0; i < len; i++) mx*=3;
    std::vector<std::string> possible_moves;
    for (int i = 0; i < mx; i++) {
        int cpy = i;
        int height = init_height;
        bool possible = true;
        std::string mv;
        while (cpy) {
            char symbol = "+*/"[cpy%3];
            switch (symbol) {
                case '*':
                    height++;
                    break;
                case '/':
                    height--;
                    break;
            }
            cpy/=3;
            if (height < 0 || height > 1) {
                possible = false;
                break;
            }
            mv.push_back(symbol);
        }
        while (mv.size() < len) mv.push_back('+');
        if (possible) {
            possible_moves.push_back(mv);
        }
    }
    return possible_moves;
}
//
std::vector<std::string> ProduceAllCombs(const std::vector<string>& prev) {

    for (const auto mv: prev) {
        for (const auto& jp: mv) {

        }
    }



}


void TripleJumpDfs(std::vector<vector<state>>& tripled_states_stack, std::vector<std::vector<state>>& best_solutions, size_t jmp_n) {

    size_t total_size = 0;
    for (const auto& jmp : tripled_states_stack) {
        total_size+=jmp.size();
    }

    if (best_solutions.empty() || total_size >= best_solutions.back().size()) {
        if (!best_solutions.empty() && total_size > best_solutions.back().size()) {
            best_solutions.clear();
        }
        std::vector<state> unpacked_states;
        for (const auto& jmp : tripled_states_stack) {
            for (const auto& mv : jmp) {
                unpacked_states.push_back(mv);
            }
        }
        best_solutions.push_back(unpacked_states);
    }

    auto& last_state = tripled_states_stack.back().back();

    // all combs
    for (const auto& move_seq: pos_move_seq[jmp_n][last_state.is_tower[last_state.pos.first][last_state.pos.second]]) {
        bool possible = true;
        int curr_number = last_state.current_number;
        for (size_t i = 0; i < move_seq.size(); ++i) {
            const int mv_n = last_state.moves_made + 1 + i;
            switch (move_seq[i]) {
                case '*':
                    curr_number *= mv_n;
                    break;
                case '/':
                    if (curr_number % (mv_n) != 0) {
                        possible = false;
                    }
                    curr_number /= mv_n;
                    break;
                case '+':
                    curr_number += mv_n;
                    break;

            }
        }
        if (!possible) continue;

        // std::cout <<  last_state.current_number << " " << curr_number  << " _ " <<  move_seq << jmp_n << std::endl;

        if (numerated_cells.contains(curr_number)) {

            // std::cout << curr_number << " YES " << jmp_n << std::endl;
            const auto target_pos = numerated_cells[curr_number];
            const auto all_possible_jumps = findThreeWayJumps(last_state, target_pos, move_seq, jmp_n);

            for (const auto& possible_jump: all_possible_jumps) {
                tripled_states_stack.push_back(possible_jump);

                TripleJumpDfs(tripled_states_stack, best_solutions, jmp_n);
                tripled_states_stack.pop_back();
            }
        }
    }

}


void solve(){

    pos_move_seq.resize(20);
    const int K = 9;
    // for (size_t i = 3; i <= 3; i++) {
    //     pos_move_seq[i] = {ProduceAllCombs(0,i), ProduceAllCombs(1, i)};
    // }

    for (size_t i = 3; i <= K; i++) {
        pos_move_seq[i] = {ProduceAllCombs(0,i), ProduceAllCombs(1, i)};
    }

    vector<state> first_section{};
    state init_state{};

    {
        init_state.visited[7][0] = true;
        init_state.is_tower[7][0] = true;
        init_state.pos = {7,0};
        init_state.current_number = 0;
        init_state.moves_made = 0;
        first_section.push_back(init_state);

        init_state.visited[6][2] = true;
        init_state.is_tower[6][2] = true;
        init_state.pos = {6,2};
        init_state.current_number = 1;
        init_state.moves_made = 1;
        first_section.push_back(init_state);

        init_state.visited[5][4] = true;
        init_state.is_tower[5][4] = true;
        init_state.pos = {5,4};
        init_state.current_number = 3;
        init_state.moves_made = 3;
        first_section.push_back(init_state);

        init_state.visited[5][6] = true;
        init_state.is_tower[5][6] = false;
        init_state.pos = {5,6};
        init_state.moves_made = 3;
        init_state.current_number = 1;
        first_section.push_back(init_state);
    }

    std::vector<vector<state>> tripled_states_stack{first_section};
    std::vector<std::vector<state>> best_solutions;
    TripleJumpDfs(tripled_states_stack, best_solutions, 3);

    tripled_states_stack.clear();
    std::vector<std::vector<state>> best_full_solutions;
    for (const auto& best_solution: best_solutions) {
        tripled_states_stack = {{best_solution}};
        for (size_t i = 7; i <= 7; i++) {
            TripleJumpDfs(tripled_states_stack, best_full_solutions, i);
        }
    }

    std::cout << best_full_solutions.size() << std::endl;

    int cc = 0;
    for (const auto& sol: best_full_solutions) {
        size_t cnt = 0;

        int empty = 0;
        // for (const auto cell: coloring_regions[1]) {
        //     if (!sol.back().visited[cell.first][cell.second]) {
        //         std::cout << cell.first << " " << cell.second << std::endl;
        //     }
        // }
        // std::cout << "------------" << std::endl;
        // std::cout << cc << std::endl;
        cc++;
        //
        // std::cout << std::endl;
        // if (empty) {
            // std::cout << "EMPTY!: " << empty << " | " << cc << std::endl;

            // for (const auto& state: sol) {
            //     std::cout  << "pos: {" << state.pos.first << ", " << state.pos.second << "}"  << std::endl;
            //     std::cout  << "number: " << state.current_number << std::endl;
            // }
            // std::cout << endl;
            //
            // for (size_t i = 0; i < 8; i++) {
            //     for (size_t g = 0; g < 8; g++) {
            //         std::cout << (sol.back().is_tower[i][g] ? "#" : "_");
            //     }
            //     std::cout << std::endl;
            // }
            //
            // for (size_t i = 0; i < 8; i++) {
            //     for (size_t g = 0; g < 8; g++) {
            //         std::cout << (sol.back().is_tower[i][g] ? "#" : "_");
            //     }
            //     std::cout << std::endl;
            // }


            // std::cout << "--------------" << std::endl;


        // for (size_t i = 0; i < 8; i++) {
        //     for (size_t g = 0; g < 8; g++) {
        //         cnt += sol.back().is_tower[i][g];
        //     }
        // }
        // std::cout << "TOWERS: " << cnt << std::endl;
    }

    auto best_sol = best_full_solutions[2];
    auto one_more_step = best_sol.back();
    one_more_step.pos = {2, 7};
    one_more_step.moves_made++;
    one_more_step.current_number *= one_more_step.moves_made;
    one_more_step.is_tower[2][7] = true;
    one_more_step.visited[2][7] = true;
    best_sol.push_back(one_more_step);




    for (const auto& state: best_sol) {
        std::cout  << "pos: {" << state.pos.first << ", " << state.pos.second << "}"  << std::endl;
        std::cout  << "number: " << state.current_number << std::endl;
    }
    std::cout << endl;

    for (size_t i = 0; i < 8; i++) {
        for (size_t g = 0; g < 8; g++) {
            std::cout << (best_sol.back().is_tower[i][g] ? "#" : "_");
        }
        std::cout << std::endl;
    }

    std::vector<std::vector<int>> values(8, vector<int>(8, -1));
    for (const auto& state: best_sol) {
        values[state.pos.first][state.pos.second] = state.current_number;
    }

    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    int answer = 0;
    for (int i = 0; i < 8; ++i) {
        for (int g = 0; g < 8; ++g) {
            if (values[i][g] != -1) continue;   // only unvisited squares
            int neighborSum = 0;
            for (int d = 0; d < 4; ++d) {
                int ni = i + dx[d];
                int ng = g + dy[d];
                if (ni < 0 || ni >= 8 || ng < 0 || ng >= 8) continue;
                if (values[ni][ng] != -1)         // neighbor was part of the path
                    neighborSum += values[ni][ng];
            }
            answer += neighborSum;
        }
    }

    std::cout << "answer: " << answer << std::endl;




}

signed main(){
    //freopen("/Users/artembreznev/CLionProjects/cp/input.txt", "r", stdin);
    // cin.tie(NULL);
    // ios_base::sync_with_stdio(false);
    int tt;
    tt = 1;
    // cin >> tt;
    while (tt--){
        solve();
        //std::cout << "------------" << endl;
    }
}
