#include <iostream>


#include <y9inc/time.h>
#include <y9inc/string.h>
#include <CLI/CLI.hpp>

#include <calc.h>




int main(int argc, char *argv[]) {
	CLI::App app;
	Param param;
	app.add_option("-s", param.size)->default_val(3);
	app.add_option("-n", param.maxNum)->default_val(75);
	app.add_option("-t", param.threadNum)->default_val(120);
	app.add_option("-l", param.loopNum)->default_val(100000);
	app.add_option("--mark", param.markPos)->default_val(std::array{-1,-1});
	app.add_option("-o", param.saveFile);

	CLI11_PARSE(app,argc,argv)
	if (param.size*param.size > param.maxNum) throw std::runtime_error("Size^2 > MaxNum");
	

	Computer core(param);
	Result res = core.run();

	std::cout << std::format(
		"{}秒\n\t横: {}\n\t縦: {}\n\t斜: {}\n平均試行回数: {}",
		(double)res.durationMs / 1000,
		res.stat.row, res.stat.column, res.stat.diagonal,
		(double)res.stat.count / res.param.loopNum
	);
}
