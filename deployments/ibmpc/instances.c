#include "instances.h"
#include "os/globals.h"  // config instance
#include "os/keyword.h"  // cmd_params_t
#include "os/hal_plat.h" // malloc free
#include "os/fatsmall_fs.h"
#include "cpuutils.h" // malloc free
#include "strlib.h" // strcmp

static const char* not_a_number = "Not a number\n";
static const char* invalid_val = "Invalid value \'%i\'\n";


int cmd_sleep (cmd_context_s* ctxt) {
	int ms;

	if (get_data_obj_type(ctxt->params) != OBJ_TYPE_NUM) {
		return 0;
	}
	ms = ctxt->params->n;
	obj_consume(&(ctxt->params));

	if (ms < 0 || ms > 3600000) { // max 1 hour
		printf_f(STDERR, invalid_val, ms);
		return 0;
	}

	delay_ms(ms);

	return 1;
}


int pc_speaker_func (cmd_context_s* ctxt) {
    int period;

    if (get_data_obj_type(ctxt->params) != OBJ_TYPE_NUM) {
        printf_f(STDERR, not_a_number);
        return 0;
    }
    period = (unsigned int)ctxt->params->n;
    obj_consume(&(ctxt->params));

	unsigned char tmp = inb(0x61);

    if (period > 0) {
	    outb(0x43, 0xb6);
	    outb(0x42, (unsigned char) (period));
	    outb(0x42, (unsigned char) (period >> 8));

        if (tmp != (tmp | 3)) {
		    outb(0x61, tmp | 3);
	    }
    } else {
        tmp &= 0xFC;
	    outb(0x61, tmp);
    }
    return 1;
}


int in_func (cmd_context_s* ctxt) {
    int addr;

    if (get_data_obj_type(ctxt->params) != OBJ_TYPE_NUM) {
        printf_f(STDERR, not_a_number);
        return 0;
    }
    addr = ctxt->params->n;
    obj_consume(&(ctxt->params));

    obj_add_num(&(ctxt->ret), inb(addr));
    return 1;
}


int out_func (cmd_context_s* ctxt) {
    int addr;
    int b;

    if (get_data_obj_type(ctxt->params) != OBJ_TYPE_NUM) {
        printf_f(STDERR, not_a_number);
        return 0;
    }
    addr = ctxt->params->n;
    obj_consume(&(ctxt->params));

    if (get_data_obj_type(ctxt->params) != OBJ_TYPE_NUM) {
        printf_f(STDERR, not_a_number);
        return 0;
    }
    b = ctxt->params->n;
    obj_consume(&(ctxt->params));

    outb(addr, b);
    return 1;
}

extern fs_t *floppyfs;

int cmd_format (cmd_context_s* ctxt) {
    char line[64];
    printf_f(STDERR, " type \"yes\"<enter> > ");

    read_f_line(fs, STDIN, line, 64);

    line[3] = '\0';
    if (strcmp(line, "yes")) {
        printf_f(STDERR, "aborted\n");
        return 1;
    }
    fs_format(floppyfs, 32);

    return cmd_fsinfo();
}



int setup_persona_commands (void) {
    keyword_add("in", "(addr) - peek", in_func);
	keyword_add("out", "<addr> <data> - poke", out_func);
    keyword_add("sleep", "[millisecs] - sleep", cmd_sleep);
    keyword_add("speaker", "[reload] - pc speaker (0:off)", cmd_sleep);
    keyword_add("format", "- format floppy", cmd_format);
	return 0;
}

