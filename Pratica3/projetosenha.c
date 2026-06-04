#include<reg51.h>

//Configurações de Hardware lcd
sfr lcd_port = 0x90;    // Porta P1
sbit rs = P1^3; // lcd
sbit en = P1^2; // lcd

// Teclado
sbit p0_0 = P0^0;
sbit p0_1 = P0^1;
sbit p0_2 = P0^2;
sbit p0_3 = P0^3;
sbit p0_4 = P0^4;
sbit p0_5 = P0^5;
sbit p0_6 = P0^6;

char pressed_char = '\0';
char keys[13] = "123456789*0#";

// Delay
void delay(unsigned int count) 
{
    int i, j;
    for(i = 0; i < count; i++)
        for(j = 0; j < 112; j++);
}

/* Envia comando para o LCD */
void lcd_command(char cmnd) 
{
    lcd_port = (lcd_port & 0x0F) | (cmnd & 0xF0);
    rs = 0;
    en = 1;
    delay(1);
    en = 0;
    delay(2);
    
    lcd_port = (lcd_port & 0x0F) | (cmnd << 4);
    en = 1;
    delay(1);
    en = 0;
    delay(5);
}

// Envia um caractere para o LCD
void lcd_char(char char_data) 
{
    lcd_port = (lcd_port & 0x0F) | (char_data & 0xF0);
    rs = 1;
    en = 1;
    delay(1);
    en = 0;
    delay(2);
    
    lcd_port = (lcd_port & 0x0F) | (char_data << 4);
    en = 1;
    delay(1);
    en = 0;
    delay(5);
}

// Verifica qual coluna do teclado foi pressionada com debounce
int check_column()
{
    if (!p0_4){
        delay(300); // Debounce
        while(!p0_4);
        return 4;
    }
    else if (!p0_5){
        delay(300);
        while(!p0_5);
        return 5;
    }
    else if (!p0_6){
        delay(300);
        while(!p0_6);
        return 6;
    }
    return 0;
}

// Identifica o caractere com base na linha e coluna
int check_column_and_line(int linha)
{
    int coluna = check_column();
    if(coluna){
        pressed_char = keys[linha * 3 + 2 - (coluna - 4)];
        return 1;
    }
    return 0;
}

// Varredura das linhas do teclado
int scan_key(void)
{
    p0_3 = 0;
    if(check_column_and_line(0)) {p0_3 = 1; return 1;}
    p0_3 = 1;
    
    p0_2 = 0;
    if(check_column_and_line(1)) {p0_2 = 1; return 1;}
    p0_2 = 1;
    
    p0_1 = 0;
    if(check_column_and_line(2)) {p0_1 = 1; return 1;}
    p0_1 = 1;
    
    p0_0 = 0;
    if(check_column_and_line(3)) {p0_0 = 1; return 1;}
    p0_0 = 1;
    
    return 0;
}

/* Escreve uma string no LCD */
void lcd_string(char *str)
{
    int i;
    for(i = 0; str[i] != 0; i++)
    {
        lcd_char(str[i]);
    }
}

/* Posiciona o cursor e escreve a string */
void lcd_string_xy(char row, char pos, char *str)
{
    if (row == 0)
        lcd_command((pos & 0x0F) | 0x80);
    else if (row == 1)
        lcd_command((pos & 0x07) | 0xC0);
    
    lcd_string(str);
}

/* Inicialização do LCD e pinos de entrada */
void lcd_init(void) 
{
    delay(20);
    lcd_command(0x02); // Retorna home
    lcd_command(0x28); // Modo 4 bits, 2 linhas
    lcd_command(0x0C); // Display ON, Cursor OFF
    lcd_command(0x06); // Auto incremento
    lcd_command(0x01); // Limpa display
    lcd_command(0x80); // Início da primeira linha
        
    p0_4 = 1; // Colunas como entrada
    p0_5 = 1;
    p0_6 = 1;
}

char pwd_input[4] = {0};

void main()
{    
    char secret_key[4] = "1234";
    int i = 0;
    
    lcd_init();
    lcd_string("Digite a senha:");
    lcd_command(0xC0); // Pula para a segunda linha
    
    /* Captura de 4 dígitos */
    for(i = 0; i < 4;)
    {
        if(scan_key())
        {
            lcd_char('*'); // privacidade
            pwd_input[i++] = pressed_char;
        }
    }
    
    /* Validação da senha inserida */
    for(i = 0; i < 4 && (pwd_input[i] == secret_key[i]); i++);
    
    if(i == 4)
        lcd_string_xy(1, 0, "Acesso liberado");
    else
        lcd_string_xy(1, 0, "Senha Incorreta");
        
    while(1); // Trava execução após resultado
}