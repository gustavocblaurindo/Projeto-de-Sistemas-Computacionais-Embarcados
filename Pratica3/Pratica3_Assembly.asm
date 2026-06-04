org 0000h

; Nomenclaturas utilizadas para facilitar a leitura do código
RS EQU p1.3
EN EQU p1.2

main: 
	mov p0, #0FFh
	clr RS
	acall FuncS
	acall DispC
	acall EntryM
	acall PrintEnterPIN

next:
	acall ReadFourDigits
	acall CheckPassword

fim: jmp $

PrintEnterPIN:
	clr RS
	mov A, #080h
	acall SendC
	setb RS
	mov A, #'E'
	acall SendC
	mov A, #'n'
	acall SendC
	mov A, #'t'
	acall SendC
	mov A, #'e'
	acall SendC
	mov A, #'r'
	acall SendC
	mov A, #' '
	acall SendC
	mov A, #'P'
	acall SendC
	mov A, #'I'
	acall SendC
	mov A, #'N'
	acall SendC
	mov A, #' '
	acall SendC
ret

ReadFourDigits:
	clr RS
	acall ScanKey
	mov A, R7
	mov R3, A
	setb RS
	mov A, #'*'
	acall SendC
	acall ScanKey
	mov A, R7
	mov R4, A
	mov A, #'*'
	acall SendC
	acall ScanKey
	mov A, R7
	mov R5, A
	mov A, #'*'
	acall SendC
	acall ScanKey
	mov A, R7
	mov R6, A
	mov A, #'*'
	acall SendC
ret

CheckPassword:
	clr RS
	mov A, #0C0h
	acall SendC
	mov A, R3
	cjne A, #'2', WrongPass
	mov A, R4
	cjne A, #'6', WrongPass
	mov A, R5
	cjne A, #'0', WrongPass
	mov A, R6
	cjne A, #'8', WrongPass
	acall PrintGranted
	ret

WrongPass:
	clr RS
	acall PrintDenied
ret

PrintGranted:
	setb RS
	mov A, #'A'
	acall SendC
	mov A, #'c'
	acall SendC
	mov A, #'e'
	acall SendC
	mov A, #'s'
	acall SendC
	mov A, #'s'
	acall SendC
	mov A, #' '
	acall SendC
	mov A, #'G'
	acall SendC
	mov A, #'r'
	acall SendC
	mov A, #'a'
	acall SendC
	mov A, #'n'
	acall SendC
	mov A, #'t'
	acall SendC
	mov A, #'e'
	acall SendC
	mov A, #'d'
	acall SendC
ret

PrintDenied:
	setb RS
	mov A, #'A'
	acall SendC
	mov A, #'c'
	acall SendC
	mov A, #'e'
	acall SendC
	mov A, #'s'
	acall SendC
	mov A, #'s'
	acall SendC
	mov A, #' '
	acall SendC
	mov A, #'D'
	acall SendC
	mov A, #'e'
	acall SendC
	mov A, #'n'
	acall SendC
	mov A, #'i'
	acall SendC
	mov A, #'e'
	acall SendC
	mov A, #'d'
	acall SendC
ret

FuncS:
	clr p1.4
	setb p1.5
	clr p1.6
	clr p1.7
	acall clk
	acall Delay
	acall clk
	clr p1.4
	clr p1.5
	clr p1.6
	setb p1.7
	acall clk
	acall Delay
ret

DispC:
	clr p1.4
	clr p1.5
	clr p1.6
	clr p1.7
	acall clk
	setb p1.4
	setb p1.5
	setb p1.6
	setb p1.7
	acall clk
	acall Delay
ret

EntryM:
	clr p1.4
	clr p1.5
	clr p1.6
	clr p1.7
	acall clk
	clr p1.4
	setb p1.5
	setb p1.6
	clr p1.7
	acall clk
	acall Delay
ret

clk:
	setb EN
	clr EN
ret

SendC:
	mov C, ACC.7
	mov p1.7, C
	mov C, ACC.6
	mov p1.6, C
	mov C, ACC.5
	mov p1.5, C
	mov C, ACC.4
	mov p1.4, C
	acall clk
	mov C, ACC.3
	mov p1.7, C
	mov C, ACC.2
	mov p1.6, C
	mov C, ACC.1
	mov p1.5, C
	mov C, ACC.0
	mov p1.4, C
	acall clk
	acall Delay
ret
	
Delay:
	mov R0, #50
	DJNZ R0, $
ret

ScanKey:
	clr p0.3
	acall IDCode0
	setb p0.3
	jb F0, Done
	clr p0.2
	acall IDCode1
	setb p0.2
	jb F0, Done
	clr p0.1
	acall IDCode2
	setb p0.1
	jb F0, Done
	clr p0.0
	acall IDCode3
	setb p0.0
	jb F0, Done
	jmp ScanKey

Done:
	clr F0
ret

IDCode0:
	jnb p0.4, KeyCode03
	jnb p0.5, KeyCode13
	jnb p0.6, KeyCode23
ret

KeyCode03:
	setb F0
	acall ESPSOL
	mov R7, #'3'
ret

KeyCode13:
	setb F0
	acall ESPSOL
	mov R7, #'2'
ret

KeyCode23:
	setb F0
	acall ESPSOL
	mov R7, #'1'
ret

IDCode1:
	jnb p0.4, KeyCode02
	jnb p0.5, KeyCode12
	jnb p0.6, KeyCode22
ret

KeyCode02:
	setb F0
	acall ESPSOL
	mov R7, #'6'
ret

KeyCode12:
	setb F0
	acall ESPSOL
	mov R7, #'5'
ret

KeyCode22:
	setb F0
	acall ESPSOL
	mov R7, #'4'
ret

IDCode2:
	jnb p0.4, KeyCode01
	jnb p0.5, KeyCode11
	jnb p0.6, KeyCode21
ret

KeyCode01:
	setb F0
	acall ESPSOL
	mov R7, #'9'
ret

KeyCode11:
	setb F0
	acall ESPSOL
	mov R7, #'8'
ret

KeyCode21:
	setb F0
	acall ESPSOL
	mov R7, #'7'
ret

IDCode3:
	jnb p0.4, KeyCode00
	jnb p0.5, KeyCode10
	jnb p0.6, KeyCode20
ret

KeyCode00:
	setb F0
	acall ESPSOL
	mov R7, #'#'
ret

KeyCode10:
	setb F0
	acall ESPSOL
	mov R7, #'0'
ret

KeyCode20:
	setb F0
	acall ESPSOL
	mov R7, #'*'
ret

Stop: jmp $

ESPSOL: 
	mov A, P0
	anl A, #070h
	cjne A, #070h, ESPSOL
	mov TMOD, #01h
	mov TH0, #08Ah
	mov TL0, #0CFh
	setb TR0
	jnb TF0, $
	clr TR0
	clr TF0
ret

end
