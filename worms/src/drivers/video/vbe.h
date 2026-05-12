#ifndef _LCOM_VBE_H_
#define _LCOM_VBE_H_

#include <lcom/lcf.h>

/* --- BIOS & VBE INTERRUPTS --- */
#define BIOS_VIDEO_SERV 0x10    // Vector de interrupção para serviços de vídeo da BIOS

/* --- AH REGISTERS (FUNCTIONS) --- */
#define VBE_CALL        0x4F    // Identificador para invocar uma função VBE
#define BIOS_SET_MODE   0x00    // Função standard da BIOS para mudar modo

/* --- AL REGISTERS (SUB-FUNCTIONS) --- */
#define VBE_CTRL_INFO   0x00    // Devolve informações sobre o controlador
#define VBE_MODE_INFO   0x01    // Devolve informações sobre um modo VBE específico
#define VBE_SET_MODE    0x02    // Configura o modo de vídeo VBE
#define VBE_SET_START   0x07    // Set/Get Display Start (page flipping)
#define TEXT_MODE       0x03    // Modo de texto standard (80x25) do Minix

/* --- VBE 07h (SET DISPLAY START) FLAGS --- */
#define VBE_START_VSYNC  BIT(7) // BL=0x80: wait for vertical retrace before switching

/* --- CONFIGURATION BITS --- */
#define VBE_LINEAR_FB   BIT(14) // Bit 14 do BX: Ativa o Linear/Flat Frame Buffer

/* --- VBE RETURN VALUES (IN AX) --- */
#define VBE_SUCCESS     0x004F  // Sucesso: Função suportada (AL=4F) e chamada bem sucedida (AH=00)

/* --- COMMON VBE MODES (LAB 5) --- */
#define MODE_105        0x105   // 1024x768, Indexed Color, 8 bits
#define MODE_110        0x110   // 640x480, Direct Color, 15 bits
#define MODE_115        0x115   // 800x600, Direct Color, 24 bits
#define MODE_11A        0x11A   // 1280x1024, Direct Color, 16 bits
#define MODE_14C        0x14C   // 1152x864, Direct Color, 32 bits

/* --- COLOR MODELS --- */
#define VBE_MDL_INDEXED 0x04    // Indexed Color Model
#define VBE_MDL_DIRECT  0x06    // Direct Color Model*/

#endif /* _LCOM_VBE_H_ */
