Closed-Loop Digital SMPS Controller (dsPIC30F4011)

Archived Power Electronics & Embedded C R&D Project (2014) — MPLAB XC16
A digital closed-loop Switched-Mode Power Supply (SMPS) controller firmware engineered for the Microchip dsPIC30F4011 DSC (Digital Signal Controller), featuring complementary hardware PWM generation with dead-time insertion, simultaneous voltage/current ADC sampling, fast hardware-level over-current protection (OCP), and interrupt-driven 16×2 LCD telemetry.

⚡ Power Electronics & Control Architecture

1. Complementary Motor/Power PWM & Dead-Time Control (PWMCON1 / DTCON1):
	• Configured the dsPIC30F4011 high-speed PWM module at 20 kHz (PTPER = 0x031F at FCY = 16 MHz via 4 MHz × PLL16) in complementary output mode (PWMCON1 = 0x0077) with hardware dead-time insertion (DTCON1 = 0x000F) to prevent shoot-through in bridge topologies.
	• Dynamically modulates duty cycle (0.1% to 85%) via PDC1 using fine step increments (0.001 for voltage regulation, 0.005 for current limiting).
2. Simultaneous ADC Sensing & Fast Over-Current Protection (OCP):
	• Configured the 10-bit high-speed ADC in simultaneous multi-channel sampling mode (ADCON1 = 0x00E8), reading scaled DC bus voltage on AN8 and bidirectional load current on AN3 via an ACS712-30A Hall-effect sensor (66 mV/A).
	• Implements a high-priority inner current-limiting loop (100 µs response cycle) that rapidly throttles duty cycle whenever load current exceeds the configured threshold (desireAmp), paired with an outer constant-voltage (CV) regulation loop (desireVolt).
3. Non-Blocking 32-Bit Timer LCD Telemetry (Timer4/Timer5):
	• Decouples slow character LCD updates from the fast power control loop by pairing Timer4 and Timer5 into a 32-bit hardware timer (_T5Interrupt firing every 500 ms) to refresh real-time output voltage and current (XX.XXV XX.XXA) on a custom 4-bit HD44780 LCD driver (xlcd.c).
	• Includes fault trap ISRs (_OscillatorFail, _AddressError, _StackError, _MathError, and external fault interrupts INT0/INT2) to safely shut down indicators and halt execution under critical faults.

💻 Repository Structure

text
├── Firmware/               # Bare-metal XC16 C source & headers (PIC30F4011.c, PIC30F4011.h, def.h, xlcd.c, xlcd.h)
└── README.md
Use code with caution.
(Note: Upload the 5 core files of the final version into the Firmware/ folder; legacy test drivers like lcd2.h and JHD162A.h are omitted to keep the repository clean.)

🛠 Key Technologies & Skills Demonstrated

• Digital Signal Controllers: Microchip dsPIC30F4011 (16 MIPS, PLL16), MPLAB X & XC16 Compiler
• Power Electronics Control: Complementary PWM Generation, Dead-Time Configuration (DTCON1), Constant-Voltage (CV) & Over-Current Protection (OCP) Loops
• Analog & Sensing: Simultaneous 10-Bit ADC Sampling, Hall-Effect Current Sensing (ACS712-30A), Resistor Divider Voltage Scaling
• Embedded Architecture: 32-Bit Cascaded Hardware Timers (Timer4/5), Hardware Fault Trap Handlers, Custom 4-Bit HD44780 LCD Driver
