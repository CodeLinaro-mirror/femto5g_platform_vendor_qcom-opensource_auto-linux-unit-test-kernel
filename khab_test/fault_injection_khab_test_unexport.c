/*
* Copyright (c) 2019-2020, The Linux Foundation. All rights reserved.
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License version 2 and
* only version 2 as published by the Free Software Foundation.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
*/

#include <linux/habmm.h>
#include <linux/module.h>
#include <linux/ktf.h>

KTF_INIT();

TEST(hab_handler, Test_habmm_unexport)
{
	int32_t handle;
	int32_t open_r;
	int32_t export_r;
	int32_t unexport_r;
	uint32_t export_id;
	char size_page[4096] = "abcdefghigklmn";

	open_r = habmm_socket_open(&handle, 601, 0, 0);
	tlog(T_INFO, "fault injection Test_habmm_unexport begin: habmm_socket_open the return value open_r=%d  handle=0x%x\n", open_r, handle);
	EXPECT_INT_EQ(0, open_r);
	if (open_r < 0)
	{
		goto err;
	}

	tlog(T_INFO, "fault injection Test_habmm_unexport  size_bytes is 4096 and flag is 0\n");
	export_r = habmm_export(handle,size_page, 4096, &export_id, 0);
	tlog(T_INFO, "fault injection Test_habmm_unexport  size_bytes is 4096 and flag is 0 the return value export_r=%d export_id=%d \n", export_r, export_id);
	EXPECT_INT_EQ(0, export_r);

	/* fault injection Test_habmm_unexport  testing */
	tlog(T_INFO, "fault injection Test_habmm_unexport  testing:\n");
	unexport_r = habmm_unexport(handle, export_id, 0);
	tlog(T_INFO, "fault injection Test_habmm_unexport  testing flag is 0 the return value unexport_r=%d export_id=%d \n", unexport_r, export_id);
	EXPECT_INT_EQ(0, unexport_r);
	if (unexport_r < 0)
	{
		goto err1;
	}

	habmm_socket_close(handle);
	return;
err1:
	terr("fault injection for Test_habmm_export_fault_injection failed\n");

	return;
err:
	terr("Can't open the mmid socket\n");
	return;
}

static void add_tests(void)
{
	ADD_TEST(Test_habmm_unexport);
}


static int __init hab_ut_init(void)
{
	int ret;
	tlog(T_INFO, "fault injection khab test kernel module for hab initialising\n");
	add_tests();
	tlog(T_INFO, "fault injection khab test unexport initialized\n");
	return ret;
}

static void __exit hab_ut_exit(void)
{
	tlog(T_INFO, "fault injection khab test unexport module unloaded\n");
	KTF_CLEANUP();
}

module_init(hab_ut_init);
module_exit(hab_ut_exit);
MODULE_LICENSE("GPL v2");