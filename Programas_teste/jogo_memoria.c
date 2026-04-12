int VIDEO_MEMORY[4096];

/* Variaveis globais do jogo da memoria */
int board[16]; /* 0 = Fechada, 1 = Virada, 2 = Resolvida */
int cards[16]; 
int cursor_pos;     

void clear_screen() {
    int i;
    i = 0;
    while (i < 4096) {
        VIDEO_MEMORY[i] = 32;
        i = i + 1;
    }
}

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

void draw_board() {
    int i;
    int row;
    int col;
    int char_code;
    int x_base;
    int y_base;
    int center_x;
    int center_y;
    
    x_base = 32; 
    y_base = 22; 
    
    draw_line(x_base + 3, y_base, 15, 1);
    draw_line(x_base + 7, y_base, 15, 1);
    draw_line(x_base + 11, y_base, 15, 1);
    
    draw_line(x_base, y_base + 3, 15, 0);
    draw_line(x_base, y_base + 7, 15, 0);
    draw_line(x_base, y_base + 11, 15, 0);
    
    i = 0;
    while (i < 16) {
        row = i / 4;
        col = i - (row * 4); 
        
        center_x = x_base + (col * 4) + 1;
        center_y = y_base + (row * 4) + 1;
        
        /* Se o estado for 0 desenha '?', senao desenha a letra da carta */
        if (board[i] == 0) {
            char_code = 63; 
        } else {
            char_code = cards[i]; 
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

/* Verifica se as 16 cartas estao resolvidas (estado 2) */
int check_win() {
    int i;
    int resolved_count;
    
    i = 0;
    resolved_count = 0;
    
    while (i < 16) {
        if (board[i] == 2) {
            resolved_count = resolved_count + 1;
        }
        i = i + 1;
    }
    
    if (resolved_count == 16) {
        return 1;
    }
    return 0;
}

void main() {
    int i;
    int option;
    int is_edge;
    
    int flipped_count;
    int first_idx;
    int second_idx;
    int winner;
    
    /* Vetor da mensagem de vitoria */
    int msg_win[11];
    
    /* Inicializando "VOCE GANHOU" em ASCII */
    msg_win[0]=86; msg_win[1]=79; msg_win[2]=67; msg_win[3]=69; msg_win[4]=32; msg_win[5]=71; msg_win[6]=65; msg_win[7]=78; msg_win[8]=72; msg_win[9]=79; msg_win[10]=85;
    
    clear_screen();
    
    i = 0;
    while(i < 16) {
        board[i] = 0;
        i = i + 1;
    }
    
    /* Distribuicao das cartas (Pares: A-H) */
    cards[0]  = 65; /* A */
    cards[1]  = 66; /* B */
    cards[2]  = 67; /* C */
    cards[3]  = 68; /* D */
    cards[4]  = 69; /* E */
    cards[5]  = 70; /* F */
    cards[6]  = 71; /* G */
    cards[7]  = 72; /* H */
    cards[8]  = 66; /* B */
    cards[9]  = 65; /* A */
    cards[10] = 68; /* D */
    cards[11] = 67; /* C */
    cards[12] = 70; /* F */
    cards[13] = 69; /* E */
    cards[14] = 72; /* H */
    cards[15] = 71; /* G */
    
    cursor_pos = 0;
    flipped_count = 0;
    first_idx = 99;
    second_idx = 99;
    winner = 0;
    
    /* Loop da partida (condicionado a variavel winner) */
    while (winner == 0) {
        draw_board();
        
        option = input();
        
        /* Movimentacao do Cursor */
        if (option == 1) {
            if (cursor_pos < 12) { cursor_pos = cursor_pos + 4; }
        }
        if (option == 2) {
            if (cursor_pos > 3) { cursor_pos = cursor_pos - 4; }
        }
        if (option == 3) {
            is_edge = 0;
            if (cursor_pos == 0) { is_edge = 1; }
            if (cursor_pos == 4) { is_edge = 1; }
            if (cursor_pos == 8) { is_edge = 1; }
            if (cursor_pos == 12) { is_edge = 1; }
            if (is_edge == 0) { cursor_pos = cursor_pos - 1; }
        }
        if (option == 4) {
            is_edge = 0;
            if (cursor_pos == 3) { is_edge = 1; }
            if (cursor_pos == 7) { is_edge = 1; }
            if (cursor_pos == 11) { is_edge = 1; }
            if (cursor_pos == 15) { is_edge = 1; }
            if (is_edge == 0) { cursor_pos = cursor_pos + 1; }
        }
        
        /* 14 = Select / Enter */
        if (option == 14) {
            /* Só permite interagir se a carta estiver fechada (estado 0) */
            if (board[cursor_pos] == 0) {
                
                if (flipped_count == 0) {
                    /* Primeira carta virada */
                    board[cursor_pos] = 1;
                    first_idx = cursor_pos;
                    flipped_count = 1;
                } else {
                    if (flipped_count == 1) {
                        /* Segunda carta virada */
                        board[cursor_pos] = 1;
                        second_idx = cursor_pos;
                        
                        /* Forca o desenho na tela para o jogador ver a segunda carta */
                        draw_board();
                        
                        /* Compara as duas cartas pelo 'segredo' no array cards */
                        if (cards[first_idx] == cards[second_idx]) {
                            /* Acerto! Transforma estado em 2 (Resolvida) */
                            board[first_idx] = 2;
                            board[second_idx] = 2;
                            
                            /* Checa se o jogador ganhou após este acerto */
                            winner = check_win();
                        } else {
                            /* Erro! Pausa esperando qualquer botao para esconder de novo */
                            option = input();
                            board[first_idx] = 0;
                            board[second_idx] = 0;
                        }
                        
                        /* Zera o contador para a proxima rodada */
                        flipped_count = 0;
                    }
                }
            }
        }
        
    } /* Fim do while(winner == 0) */
    
    /* Vitoria alcançada: Esconde o cursor e atualiza a tela */
    cursor_pos = 99;
    draw_board();
    
    /* Imprime "VOCE GANHOU" na linha 40, abaixo da grade */
    print_string_at(34, 40, msg_win, 11);
    
    /* Espera o jogador apertar qualquer botao para encerrar e voltar ao SO */
    option = input();
    
    /* Limpa a sujeira de video antes de devolver o controle */
    clear_screen();
}