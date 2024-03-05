#include <fstream>
#include <boost/numeric/odeint.hpp>
#include "fprime_tester/fprime_tester.hpp"

namespace oint = boost::numeric::odeint;

double old_t;

typedef boost::array< double, 6 > state_type;
std::ofstream csvFILE;
fprime_tester tester;

std::ofstream openCSVFile() {
    // Find where the repository is put
    char temp[PATH_MAX];
    std::string currentD = getcwd(temp, sizeof(temp)) ? std::string( temp ) : std::string(""); // Get the current working directory as a string
    std::string relativeD = currentD.substr(0, currentD.find("BashTesting")); // Chop off everything that isn't in the repo

    // Make the Log File
    std::ofstream file;
    file.open(relativeD + "/BashTesting/Physics_Emulator/Storage_and_Visualization/Data_Storage/LOG2.csv");

    return file;
}

void orbitProp(const state_type &x, state_type &dx_dt, double t) {
    // if (old_t != t) { 
    //     csvFILE << t << "," << x[0] << "," << x[1] << "," << x[2] << std::endl;
    //     old_t = t;
    // };

    // Position
    dx_dt[0] = x[3];
    dx_dt[1] = x[4];
    dx_dt[2] = x[5];

    // double normX = std::sqrt(x[0]*x[0] + x[1]*x[1] + x[2]*x[2]);
    double a_multiplier = -(3.9860e14) * ( 1 / std::pow(std::sqrt(x[0]*x[0] + x[1]*x[1] + x[2]*x[2]), 3) );

    // FPRIME
    // std::cout << "Calling into FPRIME" << std::endl;
    tester.fprime_integrator();
    // std::cout << "Finished with FPRIME" << std::endl;

    // Velocity
    dx_dt[3] = a_multiplier * x[0];
    dx_dt[4] = a_multiplier * x[1];
    dx_dt[5] = a_multiplier * x[2];
}

void logger(const state_type &x, const double t) {
    csvFILE << t << "," << x[0] << "," << x[1] << "," << x[2] << std::endl;
}

int main () {
    old_t = -1.0;

    // Set up FPrime
    tester = fprime_tester();
    tester.fprime_setup();

    // Set up Log File
    csvFILE = openCSVFile();
    csvFILE << "t" << "," << "x" << "," << "y" << "," << "z" << std::endl;

    state_type x = {36000000, 0, 0, -500, 1500, -3500};
    auto rkd = oint::runge_kutta_dopri5<state_type>{};
    auto stepper = oint::make_dense_output(1.0e-6, 1.0e-6, rkd);
    // typedef oint::dense_output_runge_kutta<oint::controlled_runge_kutta<oint::runge_kutta_dopri5<state_type> > > stepper_type;
    oint::integrate_const(stepper, orbitProp, x, 0.0, (1 * 24 * 60 * 60.0), 5.0, logger);
    // oint::integrate(orbitProp, x, 0.0, (1 * 24 * 60 * 60.0), 5.0, logger);   

    // Close Flies
    tester.fprime_cleanup();
    csvFILE.close();

}