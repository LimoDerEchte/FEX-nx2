/* Layout of the guest vDSO as Linux lays out its own (arch/x86/entry/vdso/vdso-layout.lds.S): one read-execute
   PT_LOAD holding the ELF header, dynamic section and code. The RootFS's glibc (Ubuntu 2.39) did not register the
   vDSO when it was linked as an ordinary shared object (four PT_LOADs, RELRO, GNU_PROPERTY; glibc 2.42 did), so
   0.20.52's guests still made every clock call a system call. make check-guest-vdso runs both loaders. */
SECTIONS {
  . = SIZEOF_HEADERS;
  .hash : { *(.hash) } :text
  .gnu.hash : { *(.gnu.hash) }
  .dynsym : { *(.dynsym) }
  .dynstr : { *(.dynstr) }
  .gnu.version : { *(.gnu.version) }
  .gnu.version_d : { *(.gnu.version_d) }
  .gnu.version_r : { *(.gnu.version_r) }
  .dynamic : { *(.dynamic) } :text :dynamic
  .rodata : { *(.rodata*) } :text
  .text : { *(.text*) } :text
  /DISCARD/ : { *(.note.*) *(.eh_frame*) *(.got) *(.got.plt) *(.data .data.*) *(.bss .bss.*) *(.comment) }
}
PHDRS {
  text PT_LOAD FLAGS(5) FILEHDR PHDRS;
  dynamic PT_DYNAMIC FLAGS(4);
}
