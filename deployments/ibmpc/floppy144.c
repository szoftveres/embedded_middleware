#include "floppy144.h"
#include "bioscalls.h"


#define SPT_144         (0x0012)
#define HPC_144         (0x2)

#define BPB_BASE        (0x0B)

#define LBA_INVALID     (0xFFFF)

#define SECT_SIZE       (512)
#define LAST_CLUSTER    (0xFFF)

#define FAT_TABLE_OFFSET    (bpb.resvd_sects)
#define ROOT_DIR_OFFSET     (FAT_TABLE_OFFSET + (bpb.no_of_fats * bpb.sects_per_fat) + bpb.hidden_sect_l)
#define CLUSTER_OFFSET      (ROOT_DIR_OFFSET + (bpb.max_root_entries * sizeof(dir_entry_t) / bpb.bytes_per_sect))


typedef struct __attribute__((__packed__)) bpb_144_s {
    unsigned int    bytes_per_sect;
    unsigned char   sect_per_cluster;
    unsigned int    resvd_sects;
    unsigned char   no_of_fats;
    unsigned int    max_root_entries;
    unsigned int    total_sects;
    unsigned char   media_descr;
    unsigned int    sects_per_fat;

    unsigned int    sects_per_cyl;
    unsigned int    heads;
    unsigned int    hidden_sect_l;
    unsigned int    hidden_sect_h;
    unsigned int    total_sect_l;
    unsigned int    total_sect_h;

    unsigned char   drive_no;
    unsigned char   reserved;
    unsigned char   ext_boot_signature;
    unsigned int    vol_serial_id_l;
    unsigned int    vol_serial_id_h;

    char            volume_label[11];
    char            fs_type[8];
} bpb_144_t;


typedef struct __attribute__((__packed__)) dir_entry_s {
    char            name[8];
    char            ext[3];
    unsigned char   attribs;
    unsigned int    reserved;
    unsigned int    creat_time;
    unsigned int    creat_date;
    unsigned int    access_date;
    unsigned int    ignore;
    unsigned int    mod_time;
    unsigned int    mod_date;
    unsigned int    first_cluster;
    unsigned int    size_l;
    unsigned int    size_h;
} dir_entry_t;



int disk_read_lba_144 (unsigned int lba, void* buf) {
    unsigned int c = lba / (HPC_144 * SPT_144);
    unsigned int h = (lba / SPT_144) % HPC_144;
    unsigned int s = (lba % SPT_144) + 1;

    return bios_disk_read_chs(c, h, s, buf);
}

int disk_write_lba_144 (unsigned int lba, void* buf) {
    unsigned int c = lba / (HPC_144 * SPT_144);
    unsigned int h = (lba / SPT_144) % HPC_144;
    unsigned int s = (lba % SPT_144) + 1;

    return bios_disk_write_chs(c, h, s, buf);
}





