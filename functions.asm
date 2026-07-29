section .data
    const_1     dq 1.0
    const_4     dq 4.0
    const_8     dq 8.0
    const_3     dq 3.0

section .text
global f1
global df1
global f2
global df2
global f3
global df3

; f1(x) = 1 + 4 / (x^2 + 1)
f1:
    push ebp
    mov ebp, esp

    fld qword [const_4] ; st0 = 4
    fld qword [ebp + 8] ; st0 = x, st1 = 4
    fmul st0, st0 ; st0 = x^2, st1 = 4
    fadd qword [const_1] ; st0 = x^2 + 1, st1 = 4
    fdivp st1, st0 ; st0 = 4 / (x^2 + 1)
    fadd qword [const_1] ; st0 = 1 + 4 / (x^2 + 1)

    pop ebp
    ret

; df1(x) = -8x / (x^2 + 1)^2
df1:
    push ebp
    mov ebp, esp

    fld qword [ebp + 8] ; st0 = x
    fmul st0, st0 ; st0 = x^2
    fadd qword [const_1] ; st0 = x^2 + 1
    fmul st0, st0 ; st0 = (x^2 + 1)^2

    fld qword [ebp + 8] ; st0 = x, st1 = (x^2 + 1)^2
    fmul qword [const_8] ; st0 = 8x
    fchs ; st0 = -8x

    fxch st1 ; st0 = (x^2 + 1)^2, st1 = -8x
    fdivp st1, st0 ; st0 = -8x / (x^2 + 1)^2

    pop ebp
    ret

; f2(x) = x^3
f2:
    push ebp
    mov ebp, esp

    fld qword [ebp + 8] ; st0 = x
    fmul st0, st0 ; st0 = x^2
    fmul qword [ebp + 8] ; st0 = x^3
    pop ebp
    ret

; df2(x) = 3x^2
df2:
    push ebp
    mov ebp, esp

    fld qword [ebp + 8] ; st0 = x
    fmul st0, st0               ; st0 = x^2
    fmul qword [const_3]        ; st0 = 3x^2

    pop ebp
    ret

; f3(x) = 2^(-x)
f3:
    push ebp
    mov ebp, esp

    fld qword [ebp + 8]         ; st0 = x
    fchs                        ; st0 = -x

    ; 2^st0
    fld st0 ; st0 = -x, st1 = -x
    frndint  ; st0 = round(-x)
    fsub st1, st0 ; st1 = -x - round(-x) - [-0.5, 0.5]
    fxch st1 ; st0 = дробная, st1 = целая
    f2xm1 ; st0 = 2^(дробная) - 1
    fadd qword [const_1] ; st0 = 2^(дробная)
    fscale ; st0 = 2^(дробная) * 2^(целая) = 2^(-x)
    fstp st1 ; целая

    pop ebp
    ret

; df3(x) = -ln(2) * 2^(-x)
df3:
    push ebp
    mov ebp, esp

    ; 2^(-x)
    fld qword [ebp + 8] ; st0 = x
    fchs ; st0 = -x
    fld st0 ; st0 = -x, st0 = -x
    frndint ; st0 = round(-x)
    fsub st1, st0 ; st1 = -x - round(-x)
    fxch st1 ; st0 = дробная, st1 = целая
    f2xm1 ; st0 = 2^(дробная) - 1
    fadd qword [const_1] ; st0 = 2^(дробная)
    fscale ; st0 = 2^(-x)
    fstp st1 ; st0 = 2^(-x)

    fldln2 ; st0 = ln(2), st1 = 2^(-x)
    fmulp st1, st0 ; st0 = ln(2) * 2^(-x)
    fchs  ; st0 = -ln(2) * 2^(-x)

    pop ebp
    ret