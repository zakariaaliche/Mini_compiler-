; ============================================================
; Code Assembleur 8086 genere par ProLang Compiler
; USTHB - Faculte Informatique 2025-2026
; ============================================================

.MODEL SMALL
.STACK 200h

.DATA
    resultat             DW 0
    a                    DW 0
    b                    DW 0
    c                    DW 0
    d                    DW 0
    e                    DW 9
    ; --- Temporaires ---
    T0                   DW 0
    T1                   DW 0
    T2                   DW 0
    T3                   DW 0
    T4                   DW 0
    T5                   DW 0
    T6                   DW 0
    T7                   DW 0
    ; --- Chaines de sortie ---
    _str0                DB "Resultat : ", '$'
    _newline             DB 13, 10, '$'
    _buf                 DB 7, ?, 7 DUP('$')  ; buffer saisie
    _numBuf              DB 7 DUP('$')         ; buffer affichage entier

.CODE

; ---- _printInt : affiche AX en décimal signé ----
_printInt PROC NEAR
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH DI
    LEA  DI, _numBuf
    MOV  CX, 0
    CMP  AX, 0
    JGE  _pi_pos
    MOV  BYTE PTR [DI], '-'
    INC  DI
    NEG  AX
_pi_pos:
    MOV  BX, 10
_pi_loop:
    XOR  DX, DX
    DIV  BX
    PUSH DX
    INC  CX
    CMP  AX, 0
    JNE  _pi_loop
_pi_write:
    POP  DX
    ADD  DL, '0'
    MOV  [DI], DL
    INC  DI
    LOOP _pi_write
    MOV  BYTE PTR [DI], '$'
    LEA  DX, _numBuf
    MOV  AH, 09h
    INT  21h
    POP  DI
    POP  DX
    POP  CX
    POP  BX
    RET
_printInt ENDP

; ---- _readInt : lit un entier au clavier → AX ----
_readInt PROC NEAR
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    ; Vider le buffer
    MOV  BYTE PTR [_buf], 6
    LEA  DX, _buf
    MOV  AH, 0Ah
    INT  21h
    ; Nouvelle ligne
    LEA  DX, _newline
    MOV  AH, 09h
    INT  21h
    ; Conversion ASCII -> entier
    MOV  CL, [_buf+1]
    XOR  CH, CH
    LEA  SI, [_buf+2]
    XOR  AX, AX
    XOR  BX, BX
    MOV  BX, 10
    ; signe
    MOV  DL, [SI]
    CMP  DL, '-'
    JNE  _ri_noNeg
    INC  SI
    DEC  CX
    PUSH CX
    XOR  AX, AX
    JMP  _ri_loop
_ri_noNeg:
    XOR  AX, AX
    PUSH CX
_ri_loop:
    POP  CX
    JCXZ _ri_done
    MOV  DL, [SI]
    SUB  DL, '0'
    XOR  DH, DH
    IMUL BX
    ADD  AX, DX
    INC  SI
    DEC  CX
    PUSH CX
    JMP  _ri_loop
_ri_done:
    POP  CX
    ; Vérifier si négatif (regarder si premier char était '-')
    MOV  DL, [_buf+2]
    CMP  DL, '-'
    JNE  _ri_end
    NEG  AX
_ri_end:
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    RET
_readInt ENDP


MAIN PROC
    MOV  AX, @DATA
    MOV  DS, AX

L0:
    MOV  AX, 15
    MOV  T0, AX

L1:
    MOV  AX, 15
    MOV  a, AX

L2:
    MOV  AX, 20
    MOV  T1, AX

L3:
    MOV  AX, 20
    MOV  b, AX

L4:
    MOV  AX, 12
    MOV  T2, AX

L5:
    MOV  AX, 12
    MOV  c, AX

L6:
    MOV  AX, c
    MOV  BX, 3
    ADD  AX, BX
    MOV  T3, AX

L7:
    MOV  AX, T3
    MOV  d, AX

L8:
    MOV  AX, 9
    MOV  e, AX

L9:
    MOV  AX, e
    MOV  T4, AX

L10:
    MOV  AX, e
    MOV  resultat, AX

L11:
    MOV  AX, e
    MOV  BX, e
    ADD  AX, BX
    MOV  T5, AX

L12:
    MOV  AX, T5
    MOV  resultat, AX

L13:
    MOV  AX, a
    MOV  BX, b
    ADD  AX, BX
    MOV  T6, AX

L14:
    MOV  AX, T6
    MOV  resultat, AX

L15:
    MOV  AX, T6
    MOV  resultat, AX

L16:
    ; --- OUT chaine ---
    LEA  DX, _str0
    MOV  AH, 09h
    INT  21h
    LEA  DX, _newline
    MOV  AH, 09h
    INT  21h

L17:
    ; --- OUT resultat ---
    MOV  AX, resultat
    CALL _printInt
    LEA  DX, _newline
    MOV  AH, 09h
    INT  21h

L18:
    JMP  _fin

_fin:
    MOV  AH, 4Ch
    MOV  AL, 0
    INT  21h
    HLT
MAIN ENDP

END MAIN
