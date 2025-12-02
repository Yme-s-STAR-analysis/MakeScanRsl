#include <iostream>
#include <string>
#include <vector>
#include <iterator>
#include <map>

#include "TString.h"
#include "TFile.h"
#include "TGraphErrors.h"

using std::vector;
using std::map;
using std::string;
using std::cout;
using std::endl;

int main(int argc, char** argv) {
    // List of arguments (4):
    // :1: task tag, like stat or sys
    // :2: centrality

    // note, please name the files list:
    // -> path/stat.y0p5.root 

    string tag = argv[1];
    int cent = TString(argv[2]).Atoi();

    std::cout << "[LOG] Task tag: " << tag << std::endl;
    std::cout << "[LOG] Centrality: " << cent << std::endl;

    vector<const char*> energies = {
        "7",
        "9",
        "11",
        "14",
        "17",
        "19",
        "27"
    };
    map<string, const char*> engmap = {
        {"7", "7p7"},
        {"9", "9p2"},
        {"11", "11p5"},
        {"14", "14p6"},
        {"17", "17p3"},
        {"19", "19p6"},
        {"27", "27"}
    };
    vector<const char*> objects = {
        "Netp_C2",
        "Netp_C3",
        "Pro_C2",
        "Pro_C3",
        "Pro_k2",
        "Pro_k3",
        "Pro_k21",
        "Pro_k31",
        "Pro_k2n",
        "Pro_k3n",
        "Pbar_C2",
        "Pbar_C3",
        "Pbar_k2",
        "Pbar_k3",
        "Pbar_k21",
        "Pbar_k31",
        "Pbar_k2n",
        "Pbar_k3n"
    };
    const int nCums = objects.size();
    double xval[6] = { 0.1, 0.2, 0.3, 0.4, 0.5, 0.6 };

    // systematic uncertainty -> TBD
    if (tag == "sys") {
        for (auto & energy : energies) {
            int nRap = 6;
            if (energy == "27") { nRap = 5; }
            TGraphErrors* tgs[nCums];
            double x[nCums][nRap] = { 0.0 };
            double y[nCums][nRap] = { 0.0 };
            double xerr[nCums][nRap] = { 0.0 };
            double yerr[nCums][nRap] = { 0.0 };
            for (int i=0; i<nRap; i++) {
                auto tf = TFile::Open(Form("../SystematicErrorToolsRsl/%s/roots/y0p%d.root", engmap[energy], i+1));
                for (int j=0; j<nCums; j++) {
                    auto tg = (TGraphErrors*)tf->Get(objects[j]);
                    x[j][i] = xval[i];
                    xerr[j][i] = 0.0;
                    y[j][i] = double(tg->GetPointY(cent));    
                    yerr[j][i] = double(tg->GetErrorY(cent));    
                }
            }
            // save
            auto tfout = TFile::Open(Form("output/%s.%s.cent%d.root", tag.c_str(), energy, cent), "recreate");
            tfout->cd();
            for (int i=0; i<nCums; i++) {
                tgs[i] = new TGraphErrors(nRap, x[i], y[i], xerr[i], yerr[i]);
                tgs[i]->SetName(objects[i]);
                tgs[i]->Write();
            }
            tfout->Close();
        }
    }
    
    // statisitcal uncertainty
    if (tag == "stat") {
        for (auto & energy : energies) {
            int nRap = 6;
            if (energy == "27") { nRap = 5; }
            TGraphErrors* tgs[nCums];
            double x[nCums][nRap] = { 0.0 };
            double y[nCums][nRap] = { 0.0 };
            double xerr[nCums][nRap] = { 0.0 };
            double yerr[nCums][nRap] = { 0.0 };
            for (int i=0; i<nRap; i++) {
                auto tf = TFile::Open(Form("../roots/%s/default.coll/cum.cbwc.default.y0p%dX.root", engmap[energy], i+1));
                for (int j=0; j<nCums; j++) {
                    auto tg = (TGraphErrors*)tf->Get(objects[j]);
                    x[j][i] = xval[i];
                    xerr[j][i] = 0.0;
                    y[j][i] = double(tg->GetPointY(cent));    
                    yerr[j][i] = double(tg->GetErrorY(cent));    
                }
            }
            // save
            auto tfout = TFile::Open(Form("output/%s.%s.cent%d.root", tag.c_str(), energy, cent), "recreate");
            tfout->cd();
            for (int i=0; i<nCums; i++) {
                tgs[i] = new TGraphErrors(nRap, x[i], y[i], xerr[i], yerr[i]);
                tgs[i]->SetName(objects[i]);
                tgs[i]->Write();
            }
            tfout->Close();
        }
    }
    return 0;
}
