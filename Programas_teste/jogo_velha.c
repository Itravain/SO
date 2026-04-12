int VIDEO_MEMORY[4096];

/* Variaveis globais do jogo */
int board[9]; 
int cursor_pos;     

void print_char_at(int x, int y, int char_code) {
    if (y < 60) {
        if (x < 80) {
            VIDEO_MEMORY[y * 80 + x] = char_code;
        }
    }
}

int print_string_at(int x, int y, int string_array[], int size) {
    int i;
    i = 0;
    while (i < size) {
        print_char_at(x + i, y, string_array[i]);
        i = i + 1;
    }
    return x + size;
}

void draw_line(int in_x, int in_y, int size, int dir){
    int i;
    i = 0;
    while (i < size) {
        if(dir == 0){
            print_char_at( in_x + i, in_y, 31);   
        }
        else{
            print_char_at( in_x, in_y + i, 31);
        }
        i = i + 1;
    }
}

void clear_screen() {
    int i;
    i = 0;
    /* Limpa a memoria de video (4096 posicoes) com espacos em branco */
    while (i < 4096) {
        VIDEO_MEMORY[i] = 32;
        i = i + 1;
    }
}

void draw_board() {
    int i;
    int row;
    int col;
    int char_code;
    int x_base;
    int y_base;
    int center_x;
    int center_y;
    
    x_base = 34; 
    y_base = 24; 
    
    draw_line(x_base + 3, y_base, 11, 1);
    draw_line(x_base + 7, y_base, 11, 1);
    draw_line(x_base, y_base + 3, 11, 0);
    draw_line(x_base, y_base + 7, 11, 0);
    
    i = 0;
    while (i < 9) {
        row = i / 3;
        col = i - (row * 3); 
        
        center_x = x_base + (col * 4) + 1;
        center_y = y_base + (row * 4) + 1;
        
        if (board[i] == 1) {
            char_code = 88; /* X */
        } else {
            if (board[i] == 2) {
                char_code = 79; /* O */
            } else {
                char_code = 32; /* Vazio */
            }
        }
        
        print_char_at(center_x, center_y, char_code);
        
        if (i == cursor_pos) {
            print_char_at(center_x - 1, center_y, 62); 
            print_char_at(center_x + 1, center_y, 60); 
        } else {
            print_char_at(center_x - 1, center_y, 32); 
            print_char_at(center_x + 1, center_y, 32); 
        }
        
        i = i + 1;
    }
}

int check_win() {
    int p;
    p = 1;
    while (p <= 2) {
        if (board[0] == p) { if (board[1] == p) { if (board[2] == p) { return p; } } }
        if (board[3] == p) { if (board[4] == p) { if (board[5] == p) { return p; } } }
        if (board[6] == p) { if (board[7] == p) { if (board[8] == p) { return p; } } }
        
        if (board[0] == p) { if (board[3] == p) { if (board[6] == p) { return p; } } }
        if (board[1] == p) { if (board[4] == p) { if (board[7] == p) { return p; } } }
        if (board[2] == p) { if (board[5] == p) { if (board[8] == p) { return p; } } }
        
        if (board[0] == p) { if (board[4] == p) { if (board[8] == p) { return p; } } }
        if (board[2] == p) { if (board[4] == p) { if (board[6] == p) { return p; } } }
        
        p = p + 1;
    }
    return 0;
}

int check_draw() {
    int i;
    int empty_count;
    i = 0;
    empty_count = 0;
    while (i < 9) {
        if (board[i] == 0) {
            empty_count = empty_count + 1;
        }
        i = i + 1;
    }
    if (empty_count == 0) {
        return 1;
    }
    return 0;
}

void main() {
    /* Declaracao de variaveis do sistema e do jogo */
    int i;
    int option;
    int is_edge; 
    int current_player; 
    int winner;
    int is_draw;
    
    /* Vetores de strings */
    int msg_x_win[8];
    int msg_o_win[8];
    int msg_draw[6];
    int msg_finish[24]; /* Atualizado para "PRESSIONE PARA FINALIZAR" */
    
    /* Inicializando strings (ASCII) */
    /* "X GANHOU" */
    msg_x_win[0]=88; msg_x_win[1]=32; msg_x_win[2]=71; msg_x_win[3]=65; msg_x_win[4]=78; msg_x_win[5]=72; msg_x_win[6]=79; msg_x_win[7]=85;
    
    /* "O GANHOU" */
    msg_o_win[0]=79; msg_o_win[1]=32; msg_o_win[2]=71; msg_o_win[3]=65; msg_o_win[4]=78; msg_o_win[5]=72; msg_o_win[6]=79; msg_o_win[7]=85;
    
    /* "EMPATE" */
    msg_draw[0]=69; msg_draw[1]=77; msg_draw[2]=80; msg_draw[3]=65; msg_draw[4]=84; msg_draw[5]=69;
    
    /* "PRESSIONE PARA FINALIZAR" */
    msg_finish[0]=80; msg_finish[1]=82; msg_finish[2]=69; msg_finish[3]=83; msg_finish[4]=83; msg_finish[5]=73; msg_finish[6]=79; msg_finish[7]=78; msg_finish[8]=69; msg_finish[9]=32; msg_finish[10]=80; msg_finish[11]=65; msg_finish[12]=82; msg_finish[13]=65; msg_finish[14]=32; msg_finish[15]=70; msg_finish[16]=73; msg_finish[17]=78; msg_finish[18]=65; msg_finish[19]=76; msg_finish[20]=73; msg_finish[21]=90; msg_finish[22]=65; msg_finish[23]=82;

    clear_screen();
    
    /* Resetando variaveis para uma nova partida */
    i = 0;
    while(i < 9) {
        board[i] = 0;
        i = i + 1;
    }
    cursor_pos = 0;
    current_player = 1; 
    winner = 0;
    is_draw = 0;
    
    /* Loop da Partida */
    while (winner == 0) { 
        
        if (is_draw == 1) {
            winner = 3; 
        }
        
        if (winner == 0) {
            draw_board();
            option = input();
            
            if (option == 1) {
                if (cursor_pos < 6) { cursor_pos = cursor_pos + 3; }
            }
            if (option == 2) {
                if (cursor_pos > 2) { cursor_pos = cursor_pos - 3; }
            }
            if (option == 3) {
                is_edge = 0;
                if (cursor_pos == 0) { is_edge = 1; }
                if (cursor_pos == 3) { is_edge = 1; }
                if (cursor_pos == 6) { is_edge = 1; }
                if (is_edge == 0) { cursor_pos = cursor_pos - 1; }
            }
            if (option == 4) {
                is_edge = 0;
                if (cursor_pos == 2) { is_edge = 1; }
                if (cursor_pos == 5) { is_edge = 1; }
                if (cursor_pos == 8) { is_edge = 1; }
                if (is_edge == 0) { cursor_pos = cursor_pos + 1; }
            }
            
            if (option == 14) {
                if (board[cursor_pos] == 0) {
                    board[cursor_pos] = current_player;
                    
                    winner = check_win();
                    is_draw = check_draw();
                    
                    if (current_player == 1) {
                        current_player = 2;
                    } else {
                        current_player = 1;
                    }
                }
            }
        }
    }
    
    /* Fim de jogo: Oculta cursor e atualiza tabuleiro final */
    cursor_pos = 99; 
    draw_board();
    
    /* Mensagem ACIMA do tabuleiro (y=20, ajustada para coluna 28) */
    print_string_at(28, 20, msg_finish, 24);
    
    /* Mensagem ABAIXO do tabuleiro (y=38, centralizada no eixo x) */
    if (winner == 1) {
        print_string_at(36, 38, msg_x_win, 8);
    } else {
        if (winner == 2) {
            print_string_at(36, 38, msg_o_win, 8);
        } else {
            if (winner == 3) {
                print_string_at(37, 38, msg_draw, 6);
            }
        }
    }
    
    /* Aguarda qualquer entrada do usuario para sair e retornar ao SO */
    option = input();
    
    clear_screen();

}