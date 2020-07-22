obj-m := fault_injection_khab_test_export.o
obj-m += fault_injection_khab_test_import.o
obj-m += fault_injection_khab_test_open.o
obj-m += fault_injection_khab_test_unexport.o
obj-m += fault_injection_khab_test_unimport.o
obj-m += khab_test_close.o
obj-m += khab_test_export.o
obj-m += khab_test_import.o
obj-m += khab_test_open.o
obj-m += khab_test_query.o
obj-m += khab_test_recv.o
obj-m += khab_test_send.o
obj-m += khab_test_unexport.o
obj-m += khab_test_unimport.o
obj-m += khab_unittest_kprobe.o

SRC := $(shell pwd)

all:
	$(MAKE) -C $(KERNEL_SRC) M=$(SRC)

modules_install:
	$(MAKE) -C $(KERNEL_SRC) M=$(SRC) modules_install

clean:
	rm -f *.o *~ core .depend .*.cmd *.ko *.mod.c
	rm -f Module.markers Module.symvers modules.order
	rm -rf .tmp_versions Modules.symvers
