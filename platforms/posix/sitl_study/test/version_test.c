/**
 * A program that is one version newer than the library, in C. t/versions.sh makes its header, which has one more member in each struct.
 *
 *     version_test WORK_DIR
 */

#include <px4/sitl.h>

#include <stdio.h>
#include <string.h>

static int failures = 0;
#define CHECK(condition) do { if (!(condition)) { failures++; printf("line %d: %s\n", __LINE__, #condition); } } while (0)

int main(int argc, char **argv)
{
	px4_sitl_options_t options;
	px4_sitl_t *sitl = NULL;
	px4_sitl_sensors_t sensors[2];
	px4_sitl_outputs_t outputs;

	memset(&options, 0, sizeof(options));
	options.struct_size = sizeof(options);
	options.model = "none_iris";
	options.work_dir = argc > 1 ? argv[1] : "version_test";
	options.instance = 5;

	/* WHEN the program uses what the library does not have, THEN the library says so */
	options.new_option = 1;
	CHECK(px4_sitl_start(&options, &sitl) == PX4_SITL_ERROR_ARGUMENT);
	printf("%s\n", px4_sitl_error(sitl));
	px4_sitl_free(sitl);

	/* WHEN it does not use it, THEN everything works */
	options.new_option = 0;
	CHECK(px4_sitl_start(&options, &sitl) == PX4_SITL_OK);
	memset(sensors, 0, sizeof(sensors));
	sensors[0].struct_size = sensors[1].struct_size = sizeof(sensors[0]);
	sensors[0].updated = sensors[1].updated = PX4_SITL_IMU;
	sensors[0].time_us = sensors[1].time_us = 4000;
	sensors[0].accel_m_s2[2] = sensors[1].accel_m_s2[2] = -9.81f;
	CHECK(px4_sitl_step_begin(sitl, sensors, 2) == PX4_SITL_OK); /* two IMUs: the library has to find the second one */
	memset(&outputs, 0xff, sizeof(outputs));
	outputs.struct_size = sizeof(outputs);
	CHECK(px4_sitl_step_end(sitl, &outputs) == PX4_SITL_OK);
	CHECK(outputs.time_us == 4000 && outputs.struct_size == sizeof(outputs) && outputs.new_output == 0.f);

	sensors[0].time_us = sensors[1].time_us = 8000;
	sensors[1].new_sensor = 1.f;
	CHECK(px4_sitl_step_begin(sitl, sensors, 2) == PX4_SITL_ERROR_ARGUMENT);

	/* AND a struct without a size is refused */
	sensors[0].struct_size = 0;
	CHECK(px4_sitl_step_begin(sitl, sensors, 1) == PX4_SITL_ERROR_ARGUMENT);
	px4_sitl_free(sitl);

	printf("version: %d failures\n", failures);
	return failures != 0;
}
