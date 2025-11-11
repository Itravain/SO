int FP_SO;
int SP_SO;

int VIDEO_MEMORY[4096];
int INSTR_MEMORY[4096];
int HD_MEMORY[16448];
int RAM_MEMORY[2048];
int TIMER_CONF[256];

/*arrays to manage program specs*/
int prog_hd_pos[11];
int prog_size[11];
int prog_name[11];
int prog_swap_hd[11];
int prog_runned[11];

/*arrays to manage program scheduling */
int prog_queue[11];
int curr_prog;
int max_prog;
int data_size;

int swap_size;
int so_size;

/*variables to manage interface*/
int i_width;
int i_height;
int i_column;
int x_start;
int y_start;
int selected[10];
int selected_qt;
int prog_qt;
int a_pos;
int l_a_pos;

int curr_x_term;
int curr_y_term;

/*Words to display in monitor*/
int running[8];
int nf[9];
int s_p[16];
int finished[8];
int preemp[6];
int rename[6];
int delete_msg[6];  
int confirm_msg[7];   
int yes_no_msg[8]; 
int deleted_msg[7]; 


void FinishInterrupt(){
    /*setting base registers*/
    set_b_l_reg(0, 0);
    set_b_l_reg(2, 0);
    /*Turn off TIMER*/
    TIMER_CONF[0] = 0;
    TIMER_CONF[1] = 0;
    /*Turn off interruptions*/
    output(888);
    load_reg(16384-32);
    println_w(finished, 8);
    selected_qt = selected_qt - 1;
    selected[curr_prog] = 0;
    /*mark program as fineshed to run again later*/
    prog_runned[curr_prog] = 0;
    /*If there are programs to run*/
    if(selected_qt > 0){
        run(next_exec_p(), 1, 0);
    }
    TIMER_CONF[0] = 0;
    TIMER_CONF[1] = 0;
    load_reg(16384-32);
}

void ClockInterrupt(){
    /*setting base registers*/
    set_b_l_reg(0, 0);
    set_b_l_reg(2, 0);
    /*Turn off TIMER*/
    TIMER_CONF[0] = 0;
    /*Turn off INTERRUPTIONS*/
    TIMER_CONF[1] = 0;
    load_reg(16384-32);
    println_w(preemp, 6);
   

    /*Save program registers*/
    save_reg_mem(calculate_hd_pos(1) , 0);
    /*Save program data*/
    save_data(calculate_hd_pos(0), so_size, data_size);

    /*Mark program as runned before*/
    prog_runned[curr_prog] = 1;
    
    /*Interruption messsage*/
    output(777);
    
    /*Choose the next schedule program*/
    next_exec_p();
    
    run(next_exec_p(), 1, 0);
}

void PrintInterrupt(){
    output(1);
}

int calculate_hd_pos(int reg){
    int res;
    res = 16383-prog_swap_hd[curr_prog]*swap_size+1;
    if(reg == 1){
        res = res - 32;
    }
    return res;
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

int print_int_at(int x, int y, int num) {
    int divisor;
    int digito;
    int imprimindo;

    if (num == 0) {
        print_char_at(x, y, 48);
        return x + 1;
    }

    divisor = 1;
    while (divisor <= num / 10) {
        divisor = divisor * 10;
    }

    imprimindo = 0;
    while (divisor > 0) {
        digito = num / divisor;
        
        if (digito == 0) {
            digito = 0;
        } else {
            imprimindo = 1;
        }
        
        if (imprimindo == 1) {
            print_char_at(x, y, digito + 48);
            x = x + 1;
        }

        num = num - digito * divisor;
        divisor = divisor / 10;
    }
    return x;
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

void draw_interface(){
    int i;
    
    curr_prog = 0;

    x_start = (80 - i_width) / 2;
    y_start = (60 - i_height) / 2;
    i_column = x_start + 12;

    /*Draw interface Frame*/
    draw_line(x_start, y_start, i_width, 0);
    draw_line(x_start, y_start + i_height, i_width, 0);
    draw_line(x_start, y_start, i_height, 1);
    draw_line(x_start + i_width, y_start, i_height+1, 1);
    draw_line(i_column, y_start, i_height, 1);


    /*Draw arrow*/
    print_char_at(x_start+3, y_start + 3 + 2 * l_a_pos, 0);
    l_a_pos = a_pos;
    print_char_at(x_start+3, y_start + 3 + 2 * a_pos, 30);
    
    /*Print menu options*/
    i = 0;
    while (i < prog_qt) {
        print_int_at(x_start + 5, 2*i + y_start + 3, prog_name[i]);
        i = i +1;
    }

    /*Print selected options*/
    i = 0;
    while (i < prog_qt) {
        print_char_at(x_start + 9, 2*i + y_start + 3, selected[i]);
        i = i +1;
    }
}

void println_n(int num){
    print_int_at(curr_x_term, curr_y_term,num);
    curr_y_term = curr_y_term + 1;
}

void println_w(int string, int tam){
    print_string_at( curr_x_term, curr_y_term, string, tam);
    curr_y_term = curr_y_term + 1;
}

/*Load instructions from hd to instruction memory*/
void loader(int initial_hd_addr, int ini_inst_mem_addr, int program_size){
    int pos;
    pos = 0;

    while (pos < program_size){
        INSTR_MEMORY[ini_inst_mem_addr + pos] = HD_MEMORY[initial_hd_addr + pos]; 
        
        pos = pos +1;
    }
}

/*Load program data from hd to memory*/
void data_loader(int initial_hd_addr, int ini_mem_addr, int program_size){
    int pos;
    pos = 0;

    while (pos < program_size){
        RAM_MEMORY[ini_mem_addr + pos] = HD_MEMORY[initial_hd_addr + pos]; 
        
        pos = pos +1;
    }
}

void save_data(int initial_hd_addr, int ini_inst_mem_addr, int program_size){
    int pos;
    pos = 0;

    while (pos < program_size){
        HD_MEMORY[ini_inst_mem_addr + pos] = RAM_MEMORY[initial_hd_addr + pos]; 
        
        pos = pos +1;
    }
}

int list_prog(){
    int qt;
    int i;
    int pos;
    int curr_size;

    i = 1;
    pos = 0;
    qt = 0;

    while (i == 1) {
        curr_size = HD_MEMORY[pos];
 
        if (curr_size > 0){
            prog_hd_pos[qt] = pos;
            prog_size[qt] = curr_size;
            pos = pos + curr_size + 1;
            qt = qt + 1;
        }
        else{
            i = 0;
        }
    }  
    return qt;
}


int next_exec_p(){
    while(1){
        /*return if it's selected*/
        if (selected[curr_prog] == 88) {
            return curr_prog;
        }
        else{
            curr_prog = curr_prog +1;
            if(curr_prog > max_prog){
                curr_prog = 0;
            }
        }
    }
}

void set_prog_swap(){
    int i;
    int pos;
    pos = 1;
    i = 0;
    while(i < selected_qt){
        if(selected[i] == 88){
            prog_swap_hd[i] = pos;
            pos = pos + 1;
        }
        i = i + 1;
    }

}

void run(int prog_id, int preemp, int initial){
    /*Load program from hd to instruction memory*/
    loader(prog_hd_pos[prog_id] + 1, so_size, prog_size[prog_id]);
    data_loader(16383-prog_swap_hd[curr_prog]*swap_size, so_size, prog_size[prog_id]);
    /*Printing running program */  
    println_w(running, 8);
    println_n(prog_name[prog_id]);

    save_reg_mem_so();
    
    if(preemp == 1){
        /*Turn TIMER on*/
        TIMER_CONF[0] = 1;
        /*Active interruptions*/
        TIMER_CONF[1] = 1;
    }
    
    /*setting base registers and storing return parameters*/
    branch(so_size, 1500, 16383-prog_swap_hd[curr_prog]*swap_size-32);
}

void main(){
    int a;
    int option;
    int confirm;
    
    SP_SO = 0;
    FP_SO = 0;
    output(100);
    
    swap_size = 512;
    data_size = swap_size - 32;
    i_width = 55;
    i_height = 40;
    max_prog = 10;

    draw_interface();
    curr_x_term = i_column + 2;
    curr_y_term = y_start + 2;
    
    so_size = 2400;
    a = 0;
    selected_qt = 0;

    /*SO alerts*/
    /*running*/
    running[0] = 82;   /* R */
    running[1] = 117;  /* u */
    running[2] = 110;  /* n */
    running[3] = 110;  /* n */
    running[4] = 105;  /* i */
    running[5] = 110;  /* n */
    running[6] = 103;  /* g */
    running[7] = 58;   /* : */
    
    /*Finished*/
    finished[0] = 70;  /* F */
    finished[1] = 105; /* i */
    finished[2] = 110; /* n */
    finished[3] = 105; /* i */
    finished[4] = 115; /* s */
    finished[5] = 104; /* h */
    finished[6] = 101; /* e */
    finished[7] = 100; /* d */

    /*not found*/
    nf[0] = 110;  /* n */
    nf[1] = 111;  /* o */
    nf[2] = 116;  /* t */
    nf[3] = 32;   /* (space) */
    nf[4] = 102;  /* f */
    nf[5] = 111;  /* o */
    nf[6] = 117;  /* u */
    nf[7] = 110;  /* n */
    nf[8] = 100;  /* d */

    /*Select a program*/
    s_p[0] = 83;   /* S */
    s_p[1] = 101;  /* e */
    s_p[2] = 108;  /* l */
    s_p[3] = 101;  /* e */
    s_p[4] = 99;   /* c */
    s_p[5] = 116;  /* t */
    s_p[6] = 32;   /* (space) */
    s_p[7] = 97;   /* a */
    s_p[8] = 32;   /* (space) */
    s_p[9] = 112;  /* p */
    s_p[10] = 114; /* r */
    s_p[11] = 111; /* o */
    s_p[12] = 103; /* g */
    s_p[13] = 114; /* r */
    s_p[14] = 97;  /* a */
    s_p[15] = 109; /* m */

    /*Preemption*/
    preemp[0] = 112; /* p */
    preemp[1] = 114; /* r */
    preemp[2] = 101; /* e */
    preemp[3] = 101; /* e */
    preemp[4] = 109; /* m */
    preemp[5] = 112; /* p */

    /*Rename program*/
    rename[0] = 114; /* r */
    rename[1] = 101; /* e */
    rename[2] = 110; /* n */
    rename[3] = 97;  /* a */
    rename[4] = 109; /* m */
    rename[5] = 101; /* e */

    /*Delete program*/
    delete_msg[0] = 100; /* d */
    delete_msg[1] = 101; /* e */
    delete_msg[2] = 108; /* l */
    delete_msg[3] = 101; /* e */
    delete_msg[4] = 116; /* t */
    delete_msg[5] = 101; /* e */

    /*Confirm action*/
    confirm_msg[0] = 99;  /* c */
    confirm_msg[1] = 111; /* o */
    confirm_msg[2] = 110; /* n */
    confirm_msg[3] = 102; /* f */
    confirm_msg[4] = 105; /* i */
    confirm_msg[5] = 114; /* r */
    confirm_msg[6] = 109; /* m */

    /*Yes/No question*/
    yes_no_msg[0] = 121; /* y */
    yes_no_msg[1] = 101; /* e */
    yes_no_msg[2] = 115; /* s */
    yes_no_msg[3] = 47;  /* / */
    yes_no_msg[4] = 110; /* n */
    yes_no_msg[5] = 111; /* o */
    yes_no_msg[6] = 32;  /* (space) */
    yes_no_msg[7] = 63;  /* ? */

    /*Deleted message*/
    deleted_msg[0] = 100; /* d */
    deleted_msg[1] = 101; /* e */
    deleted_msg[2] = 108; /* l */
    deleted_msg[3] = 101; /* e */
    deleted_msg[4] = 116; /* t */
    deleted_msg[5] = 101; /* e */
    deleted_msg[6] = 100; /* d */

    /*Prescaler timer 1*/
    TIMER_CONF[2] = 1;
    /*Interrupt period timer 1*/
    TIMER_CONF[4] = 10;

    /*identify programs in memory*/
    prog_qt = list_prog();

    /*initial program names*/
    while (a < prog_qt) {
        prog_name[a] = a+1;
        a = a + 1; 
    }
    a = 0;
    while (a < prog_qt) {
        selected[a] = 0;
        a = a + 1; 
    }

    a = 0;
    a_pos = 0;

    /* Print shell options */
    while (1)
    {   
        draw_interface();
        option = input();
        
        /*Down*/
        if(option == 1){
            if (a_pos > 0) {
                a_pos = a_pos - 1;
            }  
        }
        /*UP*/
        if(option == 2){
            if (a_pos < prog_qt - 1) {
                a_pos = a_pos + 1;
            }  
        }
        /*Select*/
        if(option == 14){
            if(selected[a_pos] == 0) {
                selected[a_pos] = 88;
                selected_qt = selected_qt + 1;
            }
            else {
                selected[a_pos] = 0;
                selected_qt = selected_qt - 1;
            }
        }

        /*run*/
        if(option == 15){
            if (selected_qt == 0) {
                println_w(s_p, 16);
            }
            else{
                /* Load program */
                next_exec_p();
                set_prog_swap();
                loader(prog_hd_pos[curr_prog] + 1, so_size, prog_size[curr_prog]);
                set_b_l_reg(0, 0);
                set_b_l_reg(2, 0);
                
                if (selected_qt > 1) {
                    /*Turn TIMER on*/
                    TIMER_CONF[0] = 1;
                    /*Active interruptions*/
                    TIMER_CONF[1] = 1;
                }
                branch(so_size, 1500, 16383-prog_swap_hd[curr_prog]*swap_size-32);
                
            }
        }

        /*Rename*/
        if(option == 13){
            if (prog_qt > 0) {
                println_w(rename, 6);
                println_n(prog_name[a_pos]);
                prog_name[a_pos] = input();
            }
        }
    }
}