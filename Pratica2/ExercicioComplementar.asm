ORG 0000H

LOOP:
    CLR P3.3 ; Selecao dos pinos
    CLR P3.4
    CLR P1.1 ; Numero 8
    CLR P1.2
    SETB P1.0
    SETB P1.3
    SETB P1.4
    CLR P1.5
    CLR P1.6
    ACALL DELAY ; Delay para que a transicao entre os displays seja visivel 
    SETB P3.3
    CLR P3.4
    SETB P1.0 ; Numero 2
    CLR P1.1
    CLR P1.2
    SETB P1.3
    SETB P1.4
    SETB P1.5
    SETB P1.6
    ACALL DELAY 
    CLR P3.3 ; Numero 1
    SETB P3.4
    CLR P1.0
    CLR P1.1
    SETB P1.2
    CLR P1.3
    CLR P1.4
    SETB P1.5
    CLR P1.6
    ACALL DELAY 
    SETB P3.3 ; Numero 4
    SETB P3.4
    CLR P1.0
    CLR P1.1
    CLR P1.2
    CLR P1.3
    CLR P1.4
    CLR P1.5
    CLR P1.6
    ACALL DELAY
    SJMP LOOP ; O codigo fica num loop infinito de exibicao dos numeros em displays

DELAY:
    MOV R0, #500000000
    DJNZ R0, $
    RET

END