#include "exception.h"
#include <drivers/SerialPort.h>

/* Tableau des wrappers, defini dans exception_wrappers.S */
extern vaddr_t exception_wrapper_array[EXCEPT_NUM];

/* Nom et explication de chaque exception */
static const char *noms_exceptions[EXCEPT_NUM] = {
	"Division par zero (#DE)",
	"Debug (#DB)",
	"Interruption non masquable (NMI)",
	"Point d'arret (#BP)",
	"Debordement (#OF)",
	"Depassement de BOUND (#BR)",
	"Instruction invalide (#UD)",
	"Coprocesseur non disponible (#NM)",
	"Double faute (#DF)",
	"Coprocessor segment overrun",
	"TSS invalide (#TS)",
	"Segment non present (#NP)",
	"Faute de segment de pile (#SS)",
	"Faute de protection generale (#GP)",
	"Faute de page (#PF)",
	"Reservee",
	"Erreur virgule flottante x87 (#MF)",
	"Controle d'alignement (#AC)",
	"Machine check (#MC)",
	"Erreur virgule flottante SIMD (#XM)",
	"Virtualisation (#VE)",
	"Protection de controle (#CP)",
	"Reservee", "Reservee", "Reservee", "Reservee", "Reservee", "Reservee",
	"Injection d'hyperviseur (#HV)",
	"Communication VMM (#VC)",
	"Securite (#SX)",
	"Reservee"
};

static const char *explications_exceptions[EXCEPT_NUM] = {
	"Une instruction DIV ou IDIV a divise par zero (ou le resultat ne tient pas).",
	"Exception de debogage (pas a pas ou point d'arret materiel).",
	"Interruption non masquable : erreur materielle grave.",
	"Instruction INT3 executee sans debogueur.",
	"Instruction INTO executee alors que le drapeau OF etait a 1.",
	"Instruction BOUND : l'indice est hors des bornes du tableau.",
	"Le processeur ne reconnait pas l'instruction (code corrompu, mauvais saut ?).",
	"Instruction flottante executee alors que le FPU n'est pas disponible.",
	"Une exception s'est produite pendant le traitement d'une autre exception.",
	"Erreur du coprocesseur (obsolete).",
	"Le segment d'etat de tache (TSS) est invalide.",
	"Le segment ou la porte reference n'est pas present.",
	"Debordement de pile ou segment de pile invalide.",
	"Acces memoire ou instruction interdit (privilege, segment, IDT...).",
	"Acces a une adresse virtuelle non mappee ou interdite (voir CR2).",
	"Exception reservee par Intel.",
	"Erreur dans une operation flottante x87.",
	"Acces memoire non aligne alors que le controle d'alignement est actif.",
	"Erreur materielle detectee par le processeur.",
	"Erreur dans une operation flottante SSE.",
	"Violation detectee par la virtualisation.",
	"Violation de la protection du flot de controle.",
	"Exception reservee par Intel.", "Exception reservee par Intel.",
	"Exception reservee par Intel.", "Exception reservee par Intel.",
	"Exception reservee par Intel.", "Exception reservee par Intel.",
	"Exception injectee par l'hyperviseur.",
	"Exception de communication avec le VMM.",
	"Evenement de securite.",
	"Exception reservee par Intel."
};

sextant_ret_t exception_setup(void) {
	for (int i = 0; i < EXCEPT_NUM; i++) {
		sextant_ret_t retval = idt_set_handler(EXCEPT_BASE + i,
				exception_wrapper_array[i], 0 /* CPL0 routine */);
		if (retval != SEXTANT_OK)
			return retval;
	}
	return SEXTANT_OK;
}

/* Envoie 'valeur' en hexadecimal sur 8 chiffres (complete par des zeros) */
static void ecrireHex(PortSerie &serie, ui32_t valeur) {
	serie.ecrireMot("0x");
	for (int decalage = 28; decalage > 0 && (valeur >> decalage) == 0; decalage -= 4)
		serie.ecrireCaractere('0');
	serie.ecrireBase(valeur, 16);
}

static void ecrireRegistre(PortSerie &serie, const char *nom, ui32_t valeur) {
	serie.ecrireMot(nom);
	serie.ecrireMot("=");
	ecrireHex(serie, valeur);
	serie.ecrireMot("   ");
}

/* Detail du code d'erreur pour les exceptions qui en ont un */
static void ecrireDetailCodeErreur(PortSerie &serie, ui32_t numero, ui32_t code) {
	switch (numero) {
	case EXCEPT_PAGE_FAULT:
		serie.ecrireMot((code & 0x1) ? "  Page presente, acces interdit"
		                             : "  Page non presente");
		serie.ecrireMot((code & 0x2) ? ", en ecriture" : ", en lecture");
		serie.ecrireMot((code & 0x4) ? ", mode utilisateur" : ", mode noyau");
		break;

	case EXCEPT_INVALID_TSS:
	case EXCEPT_SEGMENT_NOT_PRESENT:
	case EXCEPT_STACK_SEGMENT_FAULT:
	case EXCEPT_GENERAL_PROTECTION:
		if (code == 0)
			break;
		/* Code d'erreur de type "selecteur" (Intel vol 3, 6.13) */
		if (code & 0x2) {
			serie.ecrireMot("  Entree de l'IDT numero ");
			serie.ecrireChiffre(code >> 3);
			if ((code >> 3) >= IRQ_BASE && (code >> 3) <= IRQ_MAX)
				serie.ecrireMot(" (IRQ sans handler)");
		} else {
			serie.ecrireMot((code & 0x4) ? "  Selecteur LDT " : "  Selecteur GDT ");
			ecrireHex(serie, code & 0xFFF8);
		}
		break;
	}
}

extern "C" void exception_handler(struct exception_frame *frame) {
	PortSerie serie;
	ui32_t numero = frame->numero;
	/* Meme niveau de privilege : le CPU n'a empile ni SS ni ESP, la pile
	   au moment de la faute commencait donc juste apres EFLAGS */
	ui32_t esp = (ui32_t)(&frame->eflags + 1);

	asm volatile("cli");

	/* Le rapport est envoye sur le port serie (COM1) : il reste lisible
	   meme si le noyau est passe en mode graphique */
	serie.ecrireMot("\n********************************************************************************\n");
	serie.ecrireMot("                                 KERNEL PANIC\n");
	serie.ecrireMot("********************************************************************************\n\n");

	serie.ecrireMot("  Exception ");
	serie.ecrireChiffre(numero);
	serie.ecrireMot(" : ");
	serie.ecrireMot(numero < EXCEPT_NUM ? noms_exceptions[numero] : "Inconnue");
	serie.ecrireMot("\n  ");
	serie.ecrireMot(numero < EXCEPT_NUM ? explications_exceptions[numero] : "");
	serie.ecrireMot("\n\n");

	serie.ecrireMot("  Code d'erreur : ");
	ecrireHex(serie, frame->code_erreur);
	ecrireDetailCodeErreur(serie, numero, frame->code_erreur);
	serie.ecrireMot("\n");

	if (numero == EXCEPT_PAGE_FAULT) {
		ui32_t cr2;
		asm volatile("movl %%cr2, %0" : "=r"(cr2));
		serie.ecrireMot("  Adresse fautive (CR2) : ");
		ecrireHex(serie, cr2);
		serie.ecrireMot("\n");
	}

	serie.ecrireMot("\n  Instruction fautive : ");
	ecrireHex(serie, frame->eip);
	serie.ecrireMot("  (gdb : list *");
	ecrireHex(serie, frame->eip);
	serie.ecrireMot(")\n\n");

	serie.ecrireMot("  Registres :\n    ");
	ecrireRegistre(serie, "EAX", frame->eax);
	ecrireRegistre(serie, "EBX", frame->ebx);
	ecrireRegistre(serie, "ECX", frame->ecx);
	ecrireRegistre(serie, "EDX", frame->edx);
	serie.ecrireMot("\n    ");
	ecrireRegistre(serie, "ESI", frame->esi);
	ecrireRegistre(serie, "EDI", frame->edi);
	ecrireRegistre(serie, "EBP", frame->ebp);
	ecrireRegistre(serie, "ESP", esp);
	serie.ecrireMot("\n    ");
	ecrireRegistre(serie, "EIP", frame->eip);
	ecrireRegistre(serie, " CS", frame->cs & 0xFFFF);
	ecrireRegistre(serie, "EFL", frame->eflags);

	serie.ecrireMot("\n\n  Le systeme est arrete. Redemarrez la machine.\n");

	/* Arret definitif du processeur */
	while (true)
		asm volatile("cli\n hlt");
}
