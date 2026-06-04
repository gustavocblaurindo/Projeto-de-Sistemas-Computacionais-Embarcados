org 0h
; A execucao comeca no endereco 0 da memoria
back:
; Rotulo do inicio do loop principal
clr p1.0 ; Coloca o bit 0 da porta 1 em 0 (Desliga LED)
acall delay ; Chamada de sub-rotina para manter o LED apagado temporariamente
setb p1.0 ; Coloca o bit 0 da porta 1 em 1 (Liga o LED)
acall delay ; Chama novamente o delay para manter o LED aceso temporariamente
sjmp back ; Volta novamente para o loop principal
delay:
; Rotulo responsavel por gerar atraso
mov r0, #0ffh ; Carrega o registrador R0 com 0xFF
again:
; Rotulo responsavel por realizar contagem novamente
mov r1, #0ffh ; Carrega o registrador R1 com 255
here:
; Rotulo responsavel pela contagem
djnz r1, here ; Decrementa R1 em 1
; Se R1 != 0, volta para "here"
; Executa 255 iteracoes, gerando atraso
djnz r0, again ; Decrementa R0 em 1
; Se R0 != 0, volta para "again"
; Repete 255 vezes
ret
; Retorna usando o endereco salvo pela instrucao acall
end