/////////==================================================/////////
/////////=================global variables=================/////////
/////////==================================================/////////
double exp_lumi = 13.0; //expected luminosity
const TString histogram_path = "/Entries_without_showering/Without_Cut/h_invmass";
const TString histogram_path_pt1 = "/Entries_without_showering/First_Cut/h_invmass1";
const TString histogram_path_pt2 = "/Entries_without_showering/Second_Cut/h_invmass2";
/////////==================================================/////////

/////////==================================================/////////
/////////=========Enhancing and scaling histograms=========/////////
void correct_hist(TH1F *hist, float scale_factor, Color_t color) {
	hist->SetStats(0);
    hist->SetLineColor(color);
    hist->SetLineWidth(2);
    hist->SetMarkerStyle(20);
    hist->SetMarkerColor(color);
    hist->GetXaxis()->CenterTitle(true);
    hist->GetYaxis()->CenterTitle(true);
    hist->GetXaxis()->SetLabelSize(0.04);
    hist->GetYaxis()->SetLabelSize(0.04);
    hist->GetXaxis()->SetTitleOffset(1.25);
    hist->GetYaxis()->SetTitleOffset(1.35);
    //hist->Rebin(4);
    
    hist->Scale(scale_factor);
    double factor_err = TMath::Sqrt(1. / scale_factor);
    for (int i = 1; i <= hist->GetNbinsX(); ++i) { 
        double originalError = hist->GetBinError(i);
        hist->SetBinError(i, originalError * factor_err);
    }
    //hist->Sumw2(0);
    hist->SetMinimum(1);
    hist->SetMaximum(10000);
    hist->GetXaxis()->SetRangeUser(1, 5);
    hist->GetYaxis()->SetTitle("Events/0.5");
    hist->SetTitle(0);
    
}
/////////==================================================/////////
/////////================ALICE Text Legend=================/////////
void draw_ALICE_text(){
    TLatex ALICE_Text;
    ALICE_Text.SetTextSize(0.06);
    ALICE_Text.SetTextFont(32);
    ALICE_Text.DrawLatexNDC(0.35, 0.81, "#sqrt{s_{NN}}= 5.36 TeV, UPC");
    ALICE_Text.DrawLatexNDC(0.35,0.73, "3.2 < #eta^{#gamma1,#gamma2} < 5.8");
    TString luminosity_text = Form("L = %.0f nb^{-1}", exp_lumi);
    ALICE_Text.DrawLatexNDC(0.35, 0.65, luminosity_text);
}

void draw_comparison(TH1F *hist1, TH1F *hist2, std::string labelhist1, std::string labelhist2) {

    hist1->GetYaxis()->SetTitleSize(0.045);
    hist1->GetYaxis()->SetTitleOffset(0.9);
    hist1->Draw();
    hist2->Draw("same");

    TLegend *leg = new TLegend(0.7, 0.6, 0.9, 0.85);
    leg->AddEntry(hist1, labelhist1.c_str());
    leg->AddEntry(hist2, labelhist2.c_str());
    leg->SetBorderSize(0);
    leg->SetTextSize(0.05);
    leg->Draw();

}

void draw_ratioplot(TH1F *hist1, TH1F *hist2){

    TH1F* ratio = (TH1F*)hist1->Clone("ratio");
    ratio->Divide(hist2);
    ratio->SetLineColor(kBlack);
    ratio->SetLineWidth(2);
    ratio->GetYaxis()->SetTitleSize(0.1);
    ratio->GetYaxis()->SetTitleOffset(0.4);
    ratio->GetYaxis()->SetLabelSize(0.08);
    ratio->GetXaxis()->SetTitleSize(0.1);
    ratio->GetXaxis()->SetTitleOffset(1.0);
    ratio->GetXaxis()->SetLabelSize(0.08);
    ratio->GetXaxis()->SetTitle("");
    ratio->GetYaxis()->SetTitle("Superchic/UPCgen");

    ratio->GetYaxis()->SetRangeUser(0, 2);

    ratio->Draw("HISTe");
    ratio->Sumw2(1);

    double xmin = ratio->GetXaxis()->GetBinLowEdge(ratio->GetXaxis()->GetFirst());
    double xmax = ratio->GetXaxis()->GetBinUpEdge(ratio->GetXaxis()->GetLast());

    TLine *line = new TLine(xmin, 1.0, xmax, 1.0);
    line->SetLineColor(kRed);
    line->SetLineWidth(2);
    line->SetLineStyle(2);
    line->Draw("same");


}

void draw_lines(float x1, float x2){

    TLine *line2GeV = new TLine(x1, 0, x1, 10000);
    TLine *line4GeV = new TLine(x2, 0, x2, 100);
    line2GeV->SetLineColor(kRed);
    line2GeV->SetLineStyle(2);
    line2GeV->SetLineWidth(3);
    line4GeV->SetLineColor(kRed);
    line4GeV->SetLineStyle(2);
    line4GeV->SetLineWidth(3);

    line2GeV->Draw();
    line4GeV->Draw();

}
void plot_ratio_focal(){
	/////////==================================================/////////
	/////////================OPENING HISTOGRAMS================/////////
	TFile *file1 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_ALL.root");
    TFile *file2 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_big_rectangle.root");
    TFile *file3 = TFile::Open("/home/kzajac/ALICE/superchic/Outputs/focal/new_output_alice_focal_small_rectangle.root");
    TFile *file4 = TFile::Open("/home/kzajac/ALICE/upcgen/Outputs/focal/new_output_alice_focal_ALL.root");
    TFile *file5 = TFile::Open("/home/kzajac/ALICE/upcgen/Outputs/focal/new_output_alice_focal_big_rectangle.root");
    TFile *file6 = TFile::Open("/home/kzajac/ALICE/upcgen/Outputs/focal/new_output_alice_focal_small_rectangle.root");
    
    TH1F *h_invmass_photons_ALL_superchic = (TH1F*)file1->Get(histogram_path);
    TH1F *h_invmass_photons_big_rectangle_superchic = (TH1F*)file2->Get(histogram_path);
    TH1F *h_invmass_photons_small_rectangle_superchic = (TH1F*)file3->Get(histogram_path);

    TH1F *h_invmass_photons_ALL_upcgen= (TH1F*)file4->Get(histogram_path);
    TH1F *h_invmass_photons_big_rectangle_upcgen = (TH1F*)file5->Get(histogram_path);
    TH1F *h_invmass_photons_small_rectangle_upcgen = (TH1F*)file6->Get(histogram_path);


    /////////==================================================/////////
    /////////================LUMINOSITY SCALING================/////////
    
    // N = sigma * L
    // L_mc = N_mc / sigma_mc
    // scale = L_exp / L_mc = L_exp * sigma_mc / N_mc
    
    // sigma_mc_superchic = 216.9168 nb
    // sigma_mc_upcgen = 186 nb
    
    
    double scale_photons_superchic = 216.9168 * exp_lumi / 50000;
    double scale_photons_upcgen = 186 * exp_lumi / 50000;

	correct_hist(h_invmass_photons_ALL_superchic, scale_photons_superchic, kBlue+1);
    correct_hist(h_invmass_photons_big_rectangle_superchic, scale_photons_superchic, kBlue+1);
    correct_hist(h_invmass_photons_small_rectangle_superchic, scale_photons_superchic, kGreen+2);
    correct_hist(h_invmass_photons_ALL_upcgen, scale_photons_upcgen, kRed+1);
    correct_hist(h_invmass_photons_big_rectangle_upcgen, scale_photons_upcgen, kRed+1);
    correct_hist(h_invmass_photons_small_rectangle_upcgen, scale_photons_upcgen, kMagenta+1);


	/////////==================================================/////////
	/////////================PLOTTING AND SAVING================/////////
	
    TCanvas *c = new TCanvas("c", "Ratio Plot", 800, 800);

    TString file_name = Form("ratio_superchic-upcgen_focal_%.0fL_ALL.png", exp_lumi);

    TPad *pad1 = new TPad("pad1", "Hists Pad", 0, 0.34, 1, 1.0);
    TPad *pad2 = new TPad("pad2", "Ratio Pad", 0, 0.04, 1, 0.34);
    pad1->Draw();
    pad2->Draw();

    pad1->cd();    
    pad1->SetLogy();
    draw_comparison(h_invmass_photons_ALL_superchic, h_invmass_photons_ALL_upcgen, "Superchic", "UPCgen");
    //draw_lines(2, 4);
	draw_ALICE_text();

    pad2->cd();
    draw_ratioplot(h_invmass_photons_ALL_superchic, h_invmass_photons_ALL_upcgen);

	c->SaveAs(file_name);
	c->Clear();

    delete c;

}

