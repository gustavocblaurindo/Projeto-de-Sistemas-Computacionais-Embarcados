#include <reg51.h>

#define GlcdDataBus P3

sbit RS  = P2^0;
sbit RW  = P2^1;
sbit EN  = P2^2;
sbit PSB = P2^3;
sbit RST = P2^5;
sbit p0_2 = P0^2;
sbit p0_4 = P0^4;
sbit p0_5 = P0^5;
sbit p0_6 = P0^6;

//Sprites
unsigned char code car_player[24]={
0x03,0x80,0x02,0x80,
0x33,0x98,0x3F,0xF8,
0x33,0x98,0x03,0x80,
0x03,0x80,0x33,0x98,
0x3F,0xF8,0x33,0x98,
0x03,0x80,0x00,0x00
};

unsigned char code car_enemy[24]={
0x03,0x80,0x0B,0xA0,
0x0F,0xE0,0x0B,0xA0,
0x03,0x80,0x03,0x80,
0x03,0x80,0x0B,0xA0,
0x0F,0xE0,0x0B,0xA0,
0x03,0x80,0x00,0x00
};

unsigned char code spr_crash[32]={
0x00,0x00,0x00,0x00,
0x00,0x00,0x05,0x00,
0x0A,0x80,0x00,0x40,
0x28,0x00,0x40,0x10,
0x20,0x00,0x14,0x10,
0x09,0x40,0x02,0x80,
0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00
};

unsigned char code ambulancia[32]={
0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,
0x1F,0xE0,0x1B,0xE0,
0x11,0xA0,0x1B,0xF8,
0x1F,0xF8,0x1F,0xF8,
0x04,0x40,0x00,0x00,
0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00
};

//Declara��o de variaveis
char road_vec[64];
char road_delta = 0;
unsigned char track_width = 54;
unsigned int km = 0;
unsigned char ac = 0;
unsigned char lives = 10;
unsigned char km_tick = 0;
int player_x = 50;
int enemy_x = 50;
int enemy_y = -16;
bit crashed = 0;


//Declara��o de delays
void delay_ms(unsigned int count)
{
    unsigned int i, j;
    for(i = 0; i < count; i++)
        for(j = 0; j < 112; j++);
}

void delay_us()
{
    unsigned char i = 12;
    while(i--);
}

//Envia um comando ao GLCD
void glcd_cmd(unsigned char c)
{
    RS = 0;
    RW = 0;
    GlcdDataBus = c;
    EN = 1;
    delay_us();
    EN = 0;
}

//Envia um dado ao GLCD
void glcd_dat(unsigned char d)
{
    RS = 1;
    RW = 0;
    GlcdDataBus = d;
    EN = 1;
    delay_us();
    EN = 0;
}

//Inicializa o GLCD
void glcd_init()
{
    PSB = 1;
    RST = 0;
    delay_ms(10);
    RST = 1;
    delay_ms(50);
    glcd_cmd(0x30);
    delay_ms(5);
    glcd_cmd(0x0C);
    glcd_cmd(0x01);
    delay_ms(15);
    glcd_cmd(0x36);
    p0_4 = 1;
    p0_5 = 1;
    p0_6 = 1;
}

//Limpa o GLCD
void glcd_clear()
{
    unsigned char i, j;
    glcd_cmd(0x36);
    for(i = 0; i < 64; i++)
    {
        glcd_cmd(0x80 | (i < 32 ? i : i - 32));
        glcd_cmd(i < 32 ? 0x80 : 0x88);
        for(j = 0; j < 16; j++)
            glcd_dat(0x00);
    }
    glcd_cmd(0x30);
    for(i = 0; i < 32; i++)
    {
        glcd_cmd(0x80 + i);
        for(j = 0; j < 16; j++)
            glcd_dat(' ');
    }
    glcd_cmd(0x36);
}

//Coloca o texto no GLCD
void put_text()
{
    glcd_cmd(0x30);
    glcd_cmd(0x8D);
    glcd_dat('K');
    glcd_dat('M');
    glcd_dat(':');
    glcd_dat((km / 100) % 10 + '0');
    glcd_dat((km / 10)  % 10 + '0');
    glcd_dat((km)       % 10 + '0');
    glcd_cmd(0x9D);
    glcd_dat('A');
    glcd_dat('C');
    glcd_dat(':');
    glcd_dat((ac / 10) % 10 + '0');
    glcd_dat((ac) % 10 + '0');
    glcd_cmd(0x36);
}

//Posiciona o cursor no modo grafico para uma linha e coluna de 2 bytes
void glcd_goto(unsigned char linha, unsigned char col)
{
    glcd_cmd(0x80 | (linha < 32 ? linha : linha - 32));
    glcd_cmd((linha < 32 ? 0x80 : 0x88) + col);
}

//Desenha o Sprite de tamanho m�ximo 16x10 no GLCD
//Cada linha do sprite tem 2 bytes, sendo separados em partes direita e esquerda
void draw_sprite(int x, int y, unsigned char code *s, unsigned char h)
{
    unsigned char i;
    int linha;
    unsigned char col;       
    unsigned char desl;       
    unsigned int  pixels;     
    unsigned int  parte_esq;  
    unsigned int  parte_dir;  
    if(x < 0 || x > 112)
        return;
    if(y < -15 || y > 63)
        return;
    col  = x / 16;
    desl = x % 16;
    for(i = 0; i < h; i++)
    {
        linha = y + i;
        if(linha < 0 || linha > 63) continue;
        //Junta os 2 bytes da linha do sprite em um unico valor de 16 bits
        pixels = ((unsigned int)s[i * 2] << 8) | s[i * 2 + 1];
        parte_esq = pixels >> desl;
        //Os bits que sobraram vao para o pr�ximo byte
        if(desl > 0)
            parte_dir = pixels << (16 - desl);
        else
            parte_dir = 0;
        //Escreve a parte esquerda
        if(parte_esq)
        {
            glcd_goto(linha, col);
            glcd_dat(parte_esq >> 8);
            glcd_dat(parte_esq);
        }
        //Escreve a parte direita 
        if(parte_dir && col < 7)
        {
            glcd_goto(linha, col + 1);
            glcd_dat(parte_dir >> 8);
            glcd_dat(parte_dir);
        }
    }
}

//L�gica de atualiza��o da pista
void update_track()
{
    unsigned char i;
    for(i = 63; i > 0; i--)
        road_vec[i] = road_vec[i - 1];
    if((km_tick & 0x0F) == 0)
    {
        if(road_delta < 4)
        {
            road_delta++;
        }
    }
    if((km_tick & 0x0F) == 8)
    {
        if(road_delta > -4)
        {
            road_delta--;
        }
    }
    if((km_tick & 0x1F) == 16)
    {
        if(road_delta > 0)
            road_delta--;
        else if(road_delta < 0)
            road_delta++;
    }
    if(road_delta >= 3)
        road_vec[0] = road_vec[1] + 2;
    else if(road_delta >= 1)
        road_vec[0] = road_vec[1] + 1;
    else if(road_delta <= -3)
        road_vec[0] = road_vec[1] - 2;
    else if(road_delta <= -1)
        road_vec[0] = road_vec[1] - 1;
    else
        road_vec[0] = road_vec[1];
    if(road_vec[0] < -5)
    {
        road_vec[0] = -5;
        road_delta =  1;
    }
    if(road_vec[0] > 8)
    {
        road_vec[0] = 8;
        road_delta = -1;
    }
}

//Desenha a pista
void draw_track()
{
    unsigned char i;
    unsigned char left;
    unsigned char right;
    unsigned int  word;
    for(i = 0; i < 64; i += 2)
    {
        left  = 14 + road_vec[i];
        right = left + track_width;
        word = 0x8000 >> (left & 15);
        glcd_goto(i, left >> 4);       
        glcd_dat(word >> 8);
        glcd_dat(word);
        word = 0x8000 >> (right & 15);
        glcd_goto(i, right >> 4);
        glcd_dat(word >> 8);
        glcd_dat(word);
    }
}

//Verifica se o botao "4" foi pressionado
bit is_left_pressed()
{
    p0_2 = 0;
    if(!p0_6)
    {
        p0_2 = 1;
        return 1;
    }
    p0_2 = 1;
    return 0;
}

//Verifica se o botao "6" foi pressionado
bit is_right_pressed()
{
    p0_2 = 0;
    if(!p0_4)
    {
        p0_2 = 1;
        return 1;
    }
    p0_2 = 1;
    return 0;
}

//Imprime a tela de game over
void game_over()
{
    glcd_clear();
    glcd_cmd(0x30);
    glcd_cmd(0x88);
    glcd_dat('G');
    glcd_dat('A');
    glcd_dat('M');
    glcd_dat('E');
    glcd_dat(' ');
    glcd_dat('O');
    glcd_dat('V');
    glcd_dat('E');
    glcd_dat('R');
    glcd_cmd(0x99);
    glcd_dat('K');
    glcd_dat('M');
    glcd_dat(':');
    glcd_dat((km / 100) % 10 + '0');
    glcd_dat((km / 10)  % 10 + '0');
    glcd_dat((km)       % 10 + '0');
    glcd_cmd(0x36);
    while(1);
}

//Reseta o jogo a cada acidente
void reset_game()
{
    unsigned char i;
    player_x = 50;
    enemy_x = 50;
    enemy_y = -16;
    crashed = 0;
    road_delta = 0;
    for(i = 0; i < 64; i++)
        road_vec[i] = 0;
}

//L�gica geral de funcionamento do jogo
void main()
{
    int amb_x;
    unsigned char left, right;
    reset_game();
    glcd_init();
    while(1)
    {
        if(!crashed)
        {
            glcd_clear();
            update_track();
            if(is_left_pressed()  && player_x > 0)
                player_x -= 3;
            if(is_right_pressed() && player_x < 112)
                player_x += 3;
            enemy_y += 3;
            km_tick++;
            if(km_tick >= 18)
            {
                km++;
                km_tick = 0;
            }
            if(enemy_y > 64)
            {
                enemy_y = -16;
                left = 14 + road_vec[0];
                enemy_x = left + 8 + (km % 18);
            }
            left  = 14 + road_vec[45];
            right = left + track_width;
            if(player_x + 4 < left || player_x + 10 > right)
                crashed = 1;
            // colis�o
            if(enemy_y + 11 > 44 && enemy_y < 56)
                if(player_x + 11 > enemy_x + 2 && player_x + 2 < enemy_x + 11)
                    crashed = 1;
            put_text();
            draw_track();
            draw_sprite(enemy_x, enemy_y, car_enemy, 12);
            draw_sprite(player_x, 45, car_player, 12);
        }
        else
        {
            ac++;
            if(lives) 
							lives--;
            amb_x = -16;
            while(amb_x < player_x)
            {
                glcd_clear();
                put_text();
                draw_track();
                draw_sprite(player_x, 45, spr_crash,   16);
                draw_sprite(amb_x,   37, ambulancia, 16);
                delay_ms(35);
                amb_x += 4;
            }
            glcd_clear();
            put_text();
            draw_track();
            draw_sprite(player_x, 45, spr_crash, 16);
            // para exatamente no acidente
            draw_sprite(player_x, 37, ambulancia, 16);
            delay_ms(1200);
            glcd_clear();
            if(lives == 0)
                game_over();
            reset_game();
        }
        delay_ms(18);
    }
}