# 8086 OS Kernel — Part 1: Timer & Keyboard Interrupts
## Project Objectives
- C & Assembly Interoperability: Inspect how C compiles into 8086 assembly, identifying activation frames (BP/SP), parameter passing, return registers, and memory segment usage (CS, DS, SS, ES).
- Interrupt Control & Context Saving: Examine how hardware interrupts are masked/unmasked (inhibir/desinhibir) and how CPU registers are preserved across Interrupt Service Routines (salvar/restaurar).
- Interrupt Vector & ISR Behavior: Analyze the stack state during a timer interrupt and observe the effects of compiler stack-frame optimizations on ISR execution.
- Keyboard I/O Handling: Modify the keyboard Interrupt Service Routine (int_teclat) to echo typed characters to screen memory, track cursor coordinates, handle carriage returns (<CR>), and trigger screen scrolling.
