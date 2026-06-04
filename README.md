# Projeto de Sistemas Computacionais Embarcados

Repositório das práticas realizadas para a disciplina **Projeto de Sistemas Computacionais Embarcados**, ministrada pelo **Prof. Dr. Emerson Carlos Pedrino**.

---

## Ferramentas Utilizadas

### Assembly (Práticas 01, 02 e 03)
Os códigos em Assembly foram escritos, simulados e o valor hexadecimal gerado no simulador **EdSim51DI**, fornecido pelo professor. A gravação do código no microcontrolador **AT89S52** foi feita por meio de um gravador também fornecido pelo professor.

Para gravar, é necessário primeiro carregar o módulo **ArduinoISP** no Arduino via **Arduino IDE 1.8.19**, seguindo o caminho: Arquivo → Exemplos → 11.ArduinoISP → ArduinoISP → Carregar.

Em seguida, conecta-se o Arduino ao microcontrolador AT89S52 conforme o esquema de ligação abaixo, e utiliza-se o software do gravador para transferir o `.hex`:

| Kit Pin | Arduino Pin |
|---------|-------------|
| D2      | 10          |
| D3      | 13          |
| D4      | 12          |
| D5      | 11          |
| GND     | GND         |
| +5V     | +5V         |

### C (Práticas 03 e 04)
Os códigos em C foram compilados no **Keil µVision**, gerando o arquivo `.hex` que é então gravado no microcontrolador pelo mesmo gravador descrito acima.

---

## Práticas

### Prática 01 – LED Blinker em Assembly

**Descrição:** Código introdutório de familiarização com o ambiente de desenvolvimento e o fluxo completo de gravação no microcontrolador AT89S52. O código implementa um piscador de LED no pino P1.0 utilizando Assembly para o processador 8051.

> ⚠️ **Observação:** O código desta prática é de autoria do professor, presente nos slides da aula (Prática 01). O grupo adicionou apenas comentários explicativos ao longo do código para fins de aprendizado.

**Conceitos explorados:**
- Instruções básicas de Assembly 8051: `CLR`, `SETB`, `SJMP`, `ACALL`, `DJNZ`, `RET`
- Manipulação de portas de I/O (porta P1)
- Geração de delay por contagem regressiva com registradores R0 e R1
- Funcionamento da pilha (stack) e da instrução `ACALL`

**Resultado:** LED piscando visivelmente, com o efeito de temporização gerado por dupla contagem regressiva (255 × 255 iterações).

---

### Prática 02 – Teclado Matricial e LCD em Assembly

**Descrição:** Implementação em Assembly de leitura de um teclado matricial 4×3 com escrita dos caracteres no display LCD (modo 4 bits), utilizando o microcontrolador AT89S52. Inclui também um exercício complementar de exibição sequencial de números em displays de 7 segmentos por multiplexação.

> ⚠️ **Observação:** O código é baseado em um pseudocódigo fornecido pelo professor nos slides da prática. Vale destacar também que a rotina de debounce **ESPSOL** foi fornecida diretamente pelo professor.

**Conceitos explorados:**
- Varredura de teclado matricial por colunas (pinos P0.0–P0.6)
- Comunicação com LCD HD44780 em modo de 4 bits (2 nibbles por byte)
- Rotinas: `FuncS`, `DispC`, `EntryM`, `ScanKey`, `SendC`, `IDCode`, `KeyCode`
- Pulsação do sinal `EN` para clock do LCD
- Multiplexação de displays de 7 segmentos (pinos P1.0–P1.6 e P3.3–P3.4)
- Simulação no **EdSim51DI**

**Resultado:** Teclas pressionadas exibidas sequencialmente no LCD; encerramento do input ao pressionar `#`. Destaca-se que o exercício complementar exibe os quatro dígitos em loop nos displays de 7 segmentos no simulador

---

### Prática 03 – Sistema de Senha com LCD (Assembly e C)

**Descrição:** Extensão direta da Prática 02, reaproveitando e modificando o mesmo código Assembly para implementar um sistema completo de autenticação por senha de 4 dígitos com teclado matricial e LCD. O projeto foi implementado paralelamente em Assembly e em C, permitindo comparação entre as duas abordagens.

> ⚠️ **Observação:** O código Assembly é uma evolução do código da Prática 02. As funções de inicialização e controle do LCD em C (`LCD_Command`, `LCD_Char`, `LCD_String`, `LCD_String_xy`, `LCD_Init`) foram fornecidas pelo professor, presentes nos slides da prática. A rotina de debounce **ESPSOL** (Assembly) da prática anterior também foi fornecida pelo professor.

**Conceitos explorados:**
- Leitura sequencial de 4 dígitos com mascaramento por `*` no display
- Verificação de senha com `CJNE` (Assembly) e comparação de vetores (C)
- Rotinas: `ReadFourDigits`, `CheckPassword`, `PrintGranted`, `PrintDenied`
- Funções em C: `scan_key`, `check_column`, `check_column_and_line`
- Simulação no **Proteus**
- Comparação Assembly vs. C: complexidade, desempenho e uso de memória

**Resultado:** Sistema funcional de autenticação; senha correta exibe "Access Granted" (Assembly) / "Acesso liberado" (C); senha incorreta exibe "Access Denied" / "Senha Incorreta".

---

### Prática 04 – Jogos em LCD e GLCD

**Descrição:** Implementação em C de três jogos para o microcontrolador AT89S52: o **Jogo do Dinossauro** em LCD (16×2), o **Jogo do Dinossauro** em GLCD (128×64) e o **Jogo Stock Car** em GLCD (128×64).

> ⚠️ **Observação:** O Jogo do Dinossauro em LCD foi desenvolvido a partir do código da Prática 03, sendo reaproveitado e adaptado para a lógica do jogo. As funções de inicialização e controle do LCD em C foram novamente utilizadas a partir dos slides do professor.

**Jogo do Dinossauro – LCD**
- Sprites personalizados armazenados na CGRAM do HD44780 (ferramenta: [LCD Character Creator](https://maxpromer.github.io/LCD-Character-Creator/))
- Salto binário entre linha superior (0x80) e inferior (0xC0)
- Obstáculos: cacto (linha inferior) e pássaro (linha superior, após 50 pontos)
- Modos dia/noite com alternância a cada 50 pontos (a partir de 100 pts), com preenchimento 0xFF para simular fundo escuro
- Aumento progressivo de velocidade via deslocamento de bits (`gamespeed = 200 >> (score/50)`)
- Penalização de pontuação ao manter o botão pressionado continuamente
- Leitura contínua do teclado durante o delay para melhor responsividade

**Jogo do Dinossauro – GLCD**
- Mesmas funções de comunicação GLCD do Stock Car (`glcd_cmd`, `glcd_dat`)
- Salto com física parabólica real ao longo das 64 linhas de resolução vertical
- Detecção de colisão por hitbox de pixels (16×16), substituindo a verificação por posição de caractere
- Redesenho dinâmico do solo a cada frame (necessário pois apagar sprites zerando pixels remove o chão)
- Gerenciamento de lixo de memória na transição dia/noite: limpeza simultânea das camadas de texto e gráfica

**Jogo Stock Car – GLCD**
- Display gráfico GLCD 128×64 (controlador ST7920), barramento de dados em P3, controle em P2
- Geração dinâmica de pista com curvas via vetor `road_vec[64]` e variável `road_delta` (–4 a +4)
- Sprites de 16×16 pixels desenhados diretamente na GDRAM com deslocamento de bits para posicionamento não alinhado
- Colisão com bordas da pista e com veículo adversário
- Animação de ambulância ao colidir; contador de KM e acidentes exibidos em modo texto
- 10 vidas disponíveis; tela de GAME OVER com quilometragem total ao fim

**Resultado:** Todos os três jogos funcionaram corretamente na placa. O modo noturno do Stock Car não foi implementado por motivos de limitações de memória do compilador Keil e da falta de tempo hábil para a realização desta parte.

---