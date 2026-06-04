#include <reg51.h>

// HARDWARE
#define GlcdDataBus P3

sbit RS   = P2^0;
sbit RW   = P2^1;
sbit EN   = P2^2;
sbit PSB  = P2^3;
sbit RST  = P2^5;

sbit p0_0 = P0^0;
sbit p0_1 = P0^1;
sbit p0_2 = P0^2;
sbit p0_3 = P0^3;
sbit p0_4 = P0^4;
sbit p0_5 = P0^5;
sbit p0_6 = P0^6;

unsigned int  score     = 0;
unsigned int  gamespeed = 200;
unsigned char jumping   = 0;
unsigned char jump_time = 0;

// --- SPRITES 16x16 (modo dia e modo noite)

unsigned char code dino_spr[32] = {
    0x00,0x1C, 0x00,0x3E, 0x00,0x7E, 0x00,0x77, 0x00,0x7F, 0x00,0xFE, 0xC3,0xFC, 0xFF,0xF8,
    0xFF,0xF0, 0x7F,0xFC, 0x3F,0xF4, 0x1F,0xC0, 0x07,0x80, 0x01,0x80, 0x03,0xC0, 0x03,0xF0
};

unsigned char code dino_n_spr[32] = {
    0xFF,0xE3, 0xFF,0xC1, 0xFF,0x81, 0xFF,0x88, 0xFF,0x80, 0xFF,0x01, 0x3C,0x03, 0x00,0x07,
    0x00,0x0F, 0x80,0x03, 0xC0,0x0B, 0xE0,0x3F, 0xF8,0x7F, 0xFE,0x7F, 0xFC,0x3F, 0xFC,0x0F
};

unsigned char code cactus_spr[32] = {
    0x00,0x00, 0x00,0x00, 0x03,0x80, 0x07,0xC0, 0x07,0xC0, 0x07,0xC0, 0x07,0xDC, 0x07,0xFC,
    0x27,0xF8, 0x77,0xF0, 0x7F,0xC0, 0x3F,0xC0, 0x0F,0xC0, 0x07,0xC0, 0x07,0xC0, 0x07,0xC0
};

unsigned char code cactus_n_spr[32] = {
    0xFF,0xFF, 0xFF,0xFF, 0xFC,0x7F, 0xF8,0x3F, 0xF8,0x3F, 0xF8,0x3F, 0xF8,0x23, 0xF8,0x03,
    0xD8,0x07, 0x88,0x0F, 0x80,0x3F, 0xC0,0x3F, 0xF0,0x3F, 0xF8,0x3F, 0xF8,0x3F, 0xF8,0x3F
};

unsigned char code bird_spr[32] = {
    0x00,0x00, 0x18,0x30, 0x3C,0x78, 0x7F,0xFC, 0xFF,0xFE, 0x7F,0xFC, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00
};

unsigned char code bird_n_spr[32] = {
    0xFF,0xFF, 0xE7,0xCF, 0xC3,0x87, 0x80,0x03, 0x00,0x01, 0x80,0x03, 0xFF,0xFF, 0xFF,0xFF,
    0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF, 0xFF,0xFF
};

unsigned char code clear_spr[32]   = {0};

unsigned char code clear_n_spr[32] = {
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF
};

// DELAY 
void delay_us() {
    unsigned char i = 12;
    while(i--);
}

void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 112; j++);
}

// ---FUNÇÕES DO GLCD-------

// Envia um byte de comando ao display
void glcd_cmd(unsigned char c) {
    RS = 0; RW = 0;
    GlcdDataBus = c;
    EN = 1; delay_us(); EN = 0;
}

// Envia um byte de dado ao display
void glcd_dat(unsigned char d) {
    RS = 1; RW = 0;
    GlcdDataBus = d;
    EN = 1; delay_us(); EN = 0;
}

// Inicializa o GLCD e habilita modo gráfico estendido
void glcd_init() {
    PSB = 1; RST = 0; delay_ms(10); RST = 1; delay_ms(50);
    glcd_cmd(0x30); delay_ms(5); // Modo básico
    glcd_cmd(0x0C);      // Display ON, cursor OFF
    glcd_cmd(0x01); delay_ms(15);   // Clear display
    glcd_cmd(0x36);      // Modo gráfico estendido
    // Ativa pull-ups nas colunas do teclado matricial
    p0_4 = 1; p0_5 = 1; p0_6 = 1;
}

// Desenha (ou apaga) a linha do chão na linha Y=24 do GLCD
// mode 0 = dia (pixels brancos = chão branco), mode 1 = noite (pixels pretos = chão preto invertido)
void glcd_draw_floor(unsigned char mode) {
    unsigned char j;
    glcd_cmd(0x36);
    glcd_cmd(0x80 | 24); // Linha Y=24 (metade superior do display)
    glcd_cmd(0x88);       // Coluna X=8 (segunda metade horizontal)
    for(j = 0; j < 16; j++) {
        glcd_dat(mode ? 0x00 : 0xFF); // 0xFF = linha de pixels; 0x00 = linha "apagada" no modo noite
    }
}

// Limpa toda a tela para o modo DIA (fundo branco)
void glcd_clear() {
    unsigned char i, j;
    glcd_cmd(0x36);
    for(i = 0; i < 64; i++) {
        glcd_cmd(0x80 | (i < 32 ? i : i - 32));
        glcd_cmd(i < 32 ? 0x80 : 0x88);
        for(j = 0; j < 16; j++) glcd_dat(0x00);
    }
    glcd_cmd(0x30);
    glcd_cmd(0x01);
    delay_ms(15);
    glcd_cmd(0x36);
    glcd_draw_floor(0); // Redezenha o chão em modo dia
}

// Limpa toda a tela para o modo NOITE (fundo preto)
void glcd_clear_night() {
    unsigned char i, j;
    glcd_cmd(0x36);
    for(i = 0; i < 64; i++) {
        glcd_cmd(0x80 | (i < 32 ? i : i - 32));
        glcd_cmd(i < 32 ? 0x80 : 0x88);
        for(j = 0; j < 16; j++) glcd_dat(0xFF);
    }
    glcd_cmd(0x30);
    glcd_cmd(0x01);
    delay_ms(15);
    glcd_cmd(0x36);
    glcd_draw_floor(1); // Redesenha o chão em modo noite
}

// Escreve uma string em modo texto básico (para placar e mensagens)
void glcd_write_string(unsigned char x_addr, unsigned char y_addr, char *str) {
    glcd_cmd(0x30); // Modo texto básico
    glcd_cmd(x_addr);
    glcd_cmd(y_addr);
    while(*str) glcd_dat(*str++);
    glcd_cmd(0x36); // Volta ao modo gráfico estendido
}

// --- DESENHO DE SPRITES---=-------
// x_byte: coluna em unidades de 2 bytes (0..7); y: linha em pixels (0..63)
void glcd_draw_sprite16x16(unsigned char x_byte, unsigned char y, const unsigned char *sprite) {
    unsigned char i;
    unsigned char base_y = y;
    glcd_cmd(0x36);
    for(i = 0; i < 16; i++) {
        // O GLCD divide a tela em duas metades verticais
        if(base_y < 32) {
            glcd_cmd(0x80 | base_y);
            glcd_cmd(0x80 | x_byte);
        } else {
            glcd_cmd(0x80 | (base_y - 32));
            glcd_cmd(0x88 | x_byte);
        }
        glcd_dat(sprite[i * 2]);
        glcd_dat(sprite[i * 2 + 1]);
        base_y++;
    }
}

// --- LÓGICA DO TECLADO MATRICIAL ---

// Verifica qual coluna (4, 5 ou 6) está ativa com debounce simples
int check_column() {
    if (!p0_4) { delay_ms(10); if(!p0_4) return 4; }
    else if (!p0_5) { delay_ms(10); if(!p0_5) return 5; }
    else if (!p0_6) { delay_ms(10); if(!p0_6) return 6; }
    return 0;
}

// Varre as 4 linhas do teclado; retorna 1 se qualquer tecla estiver pressionada
int scan_key(void) {
    p0_3 = 0;
	if(check_column()){
		p0_3 = 1;
		return 1; 
		}
	p0_3 = 1;
  p0_2 = 0;
	if(check_column()){
		p0_2 = 1;
		return 1;
	}
	p0_2 = 1;
  p0_1 = 0;
	if(check_column()){
		p0_1 = 1;
		return 1;
	} 
	p0_1 = 1;
  p0_0 = 0;
	if(check_column()){
		p0_0 = 1;
		return 1;
	}
	p0_0 = 1;
  return 0;
}

// --- ATUALIZAÇÃO DE VELOCIDADE -------
// Melhorandoa formula: gamespeed = 200 >> (score/50)
void update_speed() {
    unsigned int shift = score / 50;
    // Limita o shift para evitar que gamespeed chegue a 0
    if (shift > 5) shift = 5;
    gamespeed = 200 >> shift;
    if (gamespeed < 6) gamespeed = 6; // Mínimo absoluto de segurança
}

// CONVERSÃO DE SCORE PARA STRING
void converte_score_string(unsigned int val, char *txt) {
    txt[0] = (val / 1000) + '0';
    txt[1] = ((val % 1000) / 100) + '0';
    txt[2] = ((val % 100) / 10) + '0';
    txt[3] = (val % 10) + '0';
    txt[4] = '\0';
}

// JOGO------
void main()
{
    // Posições dos personagens (em unidades de bloco de 2 bytes, 0..7)
    unsigned char dino_y = 40;   // Y do dino no chão
    unsigned char cactus_x = 7;    // Cacto começa fora da tela à direita
    unsigned char bird_x = 0xFF; // 0xFF = pássaro inativo
    unsigned char bird_y = 15;   // Y do pássaro (linha do céu)

    unsigned char current_mode = 0; // 0 = dia, 1 = noite
    unsigned char key_pressed  = 0; // Tecla detectada durante o delay dinâmico
    unsigned char just_landed  = 0; // Flag para evitar pulo duplo imediato ao pousar
    unsigned char spr_dino; // Ponteiro para sprite atual do dino
    unsigned char spr_cactus; // Ponteiro para sprite atual do cacto
    unsigned char spr_bird;   // Ponteiro para sprite atual do pássaro

    unsigned int i, wait_steps;
    char score_txt[6];

    glcd_init();
    glcd_clear();

    // Tela de boas-vindas
    glcd_write_string(0x80, 0x82, "Dino 8051");
    delay_ms(2000);
    glcd_clear();

    while(1)
    {
        // 1. MODO DIA / NOITE
        if (score < 100) {
            current_mode = 0;
        } else if (((score / 50) % 2) == 0) {
            current_mode = 1; // Noite
        } else {
            current_mode = 0; // Dia
        }

        // Seleciona os sprites conforme o modo (dia=0,1,2 / noite=3,4,5 na CGRAM do LCD;
        // aqui usamos ponteiros diretos para os arrays de sprite)
        if (current_mode == 1) {
            // Modo noite: preenche toda a tela de preto (equivale ao lcd_char(0xFF) do LCD)
            glcd_clear_night();
            spr_dino = 1; //flag para selecionar o sprite correto na hora de desenhar
            spr_cactus = 1;
            spr_bird = 1;
        } else {
            // Modo dia: limpa a tela (fundo branco)
            glcd_clear();
            spr_dino = 0;
            spr_cactus = 0;
            spr_bird = 0;
        }

        //  2. DETECÇÃO DO BOTÃO PARA PULO 
        // key_pressed foi setado durante o delay dinâmico do frame anterior
        if (key_pressed && !jumping && !just_landed) {
            jumping = 1;
            jump_time = 5; // Duração do pulo em frames (igual ao LCD: jump_time = 5)
        }

        // 3. APAGA O DINO NA POSIÇÃO ANTERIOR E PROCESSA O PULO
        glcd_draw_sprite16x16(1, dino_y, current_mode ? clear_n_spr : clear_spr);

        if (jumping) {
            // Dino está no ar: mantém-o na linha do céu
            dino_y = 20; // Posição de topo do pulo (equivalente ao row=0 do LCD)
            jump_time--;
            if (jump_time == 0) {
                jumping  = 0;
                just_landed = 1; // Impede pulo duplo imediato (igual ao LCD)
            }
        } else {
            // Dino no chão
            dino_y = 40;
            just_landed = 0; // Reseta a flag de pouso (igual ao LCD)
        }

        // Desenha o Dino na posição atualizada
        glcd_draw_sprite16x16(1, dino_y, current_mode ? dino_n_spr : dino_spr);
        glcd_draw_floor(current_mode);

        // 4. PLACAR NA TELA
        converte_score_string(score, score_txt);
        glcd_write_string(0x80, 0x86, score_txt);

        // 5. MOVIMENTAÇÃO DO CACTO
        if (cactus_x != 0xFF) {
            // Apaga cacto na posição anterior
            glcd_draw_sprite16x16(cactus_x, 40, current_mode ? clear_n_spr : clear_spr);

            if (cactus_x > 0) {
                cactus_x--;
                glcd_draw_sprite16x16(cactus_x, 40, current_mode ? cactus_n_spr : cactus_spr);
            } else {
                // Cacto saiu da tela: decide próximo obstáculo
                glcd_draw_sprite16x16(0, 40, current_mode ? clear_n_spr : clear_spr);
                cactus_x = 7; // Sempre reinicia o cacto na borda direita
                // O pássaro é ativado quando o cacto sai da tela E o score > 50
                // (equivale ao LCD: bird_pos = 15 quando cactus_pos < 9 e score > 50)
                if (score > 50) {
                    bird_x = 7;
                }
            }
        }

        // 6. MOVIMENTAÇÃO DO PÁSSARO ---
        if (bird_x != 0xFF) {
            // Apaga pássaro na posição anterior
            glcd_draw_sprite16x16(bird_x, bird_y, current_mode ? clear_n_spr : clear_spr);

            if (bird_x > 0) {
                bird_x--;
                glcd_draw_sprite16x16(bird_x, bird_y, current_mode ? bird_n_spr : bird_spr);
            } else {
                // Pássaro saiu da tela: desativa-o
                glcd_draw_sprite16x16(0, bird_y, current_mode ? clear_n_spr : clear_spr);
                bird_x = 0xFF; // Inativo
            }
        }

        // 7. MOTOR DE COLISÃO
        if (cactus_x == 1 && !jumping) {
            break; // GAME OVER
        }
        if (bird_x == 1 && jumping) {
            break; // GAME OVER
        }

        // 8. DELAY DINÂMICO COM LEITURA DO BOTÃO 
        key_pressed = 0;
        wait_steps  = gamespeed / 5;
        if (wait_steps <= 0) wait_steps = 1;

        for (i = 0; i < wait_steps; i++) {
            if (!key_pressed && scan_key()) {
                key_pressed = 1; // Registra a primeira borda de pressão
            }
            delay_ms(5);
        }

        // 9. LÓGICA DE PONTUAÇÃO 
				if (key_pressed && jumping) {
            delay_ms(5);
            if (scan_key()) {
                // Continuou segurando o botão durante o pulo = punição
                if (score > 0) score--;
            } else {
                score++;
            }
        } else {
            score++;
        }

        // 10. ATUALIZAÇÃO DA VELOCIDADE 
        update_speed();
    }

    // SEQUÊNCIA DE GAME OVER 
    // Limpa a camada gráfica
    glcd_cmd(0x36);
    for(i = 0; i < 64; i++) {
        unsigned char col;
        glcd_cmd(0x80 | (i < 32 ? i : i - 32));
        glcd_cmd(i < 32 ? 0x80 : 0x88);
        for(col = 0; col < 16; col++) glcd_dat(0x00);
    }

    // Exibe mensagem de Game Over em modo texto
    glcd_cmd(0x30);
    glcd_cmd(0x01);
    delay_ms(15);

    glcd_write_string(0x80, 0x81, "  GAME OVER   ");

    converte_score_string(score, score_txt);
    glcd_write_string(0x90, 0x81, "Score: ");
    glcd_write_string(0x90, 0x85, score_txt);

    while(1);
}