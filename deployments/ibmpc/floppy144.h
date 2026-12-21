#ifndef __FLOPPY144_H__
#define __FLOPPY144_H__

int disk_read_lba_144 (unsigned int lba, void* buf);
int disk_write_lba_144 (unsigned int lba, void* buf);

#endif

