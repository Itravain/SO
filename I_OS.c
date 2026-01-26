int VIDEO_MEMORY[4096];
int INSTR_MEMORY[4096];
int HD_MEMORY[16448];
int RAM_MEMORY[2048];
int TIMER_CONF[256];

/*so variables*/
int so_sp;
int so_fp;

int temp_prog_reg[32];


/*hardware specs*/
int hd_size;
int main_mem_size;
int ins_mem_size;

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


void FinishInterrupt(){
    /*Turn off base registers*/
    set_b_l_reg();

    output(888);
    load_reg_mem_so();
    println_w(finished, 8);

    selected_qt = selected_qt - 1;
    selected[curr_prog] = 0;
    /*mark program as fineshed to run again later*/
    prog_runned[curr_prog] = 0;
    curr_prog = curr_prog + 1;
    /*If there are programs to run*/
    if(selected_qt > 0){
        run(next_exec_p(), 1, 0);
    }
    /*load_reg(16384-32);*/ 
    output(889);
}

void ClockInterrupt(){
    /*setting base registers on gerador_assembly*/
    /*Save program registers*/
    load_reg_mem_so();

    /*Save registers from main memory to hd*/
    
    /*Save program data and registers*/
    save_data();

    /*Mark program as runned before*/
    prog_runned[curr_prog] = 1;
    curr_prog = curr_prog + 1;
    /*Interruption messsage*/
    output(777);
    
    /*Choose the next schedule program*/
    run(next_exec_p(), 1, 0);
}

void PrintInterrupt(){
    output(1);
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
void data_loader(){
    int pos;
    int initial_hd_addr;
    pos = 0;

    initial_hd_addr = hd_size - (curr_prog+1) * swap_size;

    /*load registers to temporary space*/
    while (pos < 32){
        temp_prog_reg[pos] = HD_MEMORY[initial_hd_addr + pos];
        
        pos = pos + 1;
    }
    pos = 0;
    initial_hd_addr = initial_hd_addr + 32;
    /*load data from hd to main memory*/
    while (pos < data_size){
        RAM_MEMORY[1024 + pos] = HD_MEMORY[initial_hd_addr + pos]; 
        
        pos = pos +1;
    }
}

/*Save temporary registers and program data*/
void save_data(){
    int pos;
    int initial_hd_addr;
    pos = 0;

    initial_hd_addr = hd_size - (curr_prog+1) * swap_size;

    /*Save registers*/
    while (pos < 32){
        HD_MEMORY[initial_hd_addr + pos] = temp_prog_reg[pos];
        
        pos = pos + 1;
    }
    /*Save memory data*/
    pos = 0;
    initial_hd_addr = initial_hd_addr + 32;
    while (pos < data_size){
        HD_MEMORY[initial_hd_addr + pos] = RAM_MEMORY[1024 + pos]; 
        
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
        /*If it's select return*/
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

/*Change for flexible progrma swap position*/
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
    
    /*Change SO size only in Verilog files.*/
    
    loader(prog_hd_pos[prog_id] + 1, so_size, prog_size[prog_id]);

    /*Printing running program */  
    println_w(running, 8);
    println_n(prog_name[prog_id]);


    /*save SO registers only if its called in main function*/
    if(initial == 1){
        /*Save SO registers*/
        save_reg_mem_so();
    }    
    /*Load program data from hd to data memory only if it has runned before*/
    if(prog_runned[prog_id] == 1){
        data_loader();    
    }
    if(preemp == 1){
        /*Turn on TIMER */
        TIMER_CONF[0] = 1;
    }
    /*1175*/
    output(10);
    /*setting base registers on branch function gerador_assembly.c*/
    if(prog_runned[prog_id] == 1){
        branch_preemp();   
    }
    branch();
}

void main(){
    int a;
    int option;
    
    output(100);
    
    swap_size = 500;
    data_size = swap_size - 32;

    hd_size = 16384;
    main_mem_size = 2048;
    ins_mem_size = 4096;
    
    /*interface ratio*/
    i_width = 55;
    i_height = 40;
    max_prog = 10;

    draw_interface();
    curr_x_term = i_column + 2;
    curr_y_term = y_start + 2;
    
    so_size = 1850;
    a = 0;
    selected_qt = 0;

    /*SO alerts*/
    /*running*/
    running[0] = 82;
    running[1] = 117;
    running[2] = 110;
    running[3] = 110;
    running[4] = 105;
    running[5] = 110;
    running[6] = 103;
    running[7] = 58;
    
    /*Finished*/
    finished[0] = 70;
    finished[1] = 105;
    finished[2] = 110;
    finished[3] = 105;
    finished[4] = 115;
    finished[5] = 104;
    finished[6] = 101;
    finished[7] = 100;

    /*not found*/
    nf[0] = 110;
    nf[1] = 111;
    nf[2] = 116;
    nf[3] = 32; 
    nf[4] = 102; 
    nf[5] = 111; 
    nf[6] = 117; 
    nf[7] = 110; 
    nf[8] = 100; 

    /*Select a program*/
    s_p[0] = 83;
    s_p[1] = 101; 
    s_p[2] = 108; 
    s_p[3] = 101;
    s_p[4] = 99;  
    s_p[5] = 116; 
    s_p[6] = 32;  
    s_p[7] = 97;  
    s_p[8] = 32; 
    s_p[9] = 112; 
    s_p[10] = 114;
    s_p[11] = 111;
    s_p[12] = 103;
    s_p[13] = 114;
    s_p[14] = 97;
    s_p[15] = 109;

    /*Interrupt period timer 1*/
    TIMER_CONF[4] = 118;

    /*indentify programs in memory*/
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

    /* Print shell  options */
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
            if (a_pos < prog_qt) {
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
            if (selected_qt == 1) {
                /* Load program */
                run(next_exec_p(), 0, 1);
            }
            /*Multiple programs*/
            else{    
                set_prog_swap();           
                run(next_exec_p(), 1, 1);
            }
        }

    }
    
}