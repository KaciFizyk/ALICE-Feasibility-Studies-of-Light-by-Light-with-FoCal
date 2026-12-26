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
    hist->Scale(scale_factor);  //wczesniej nie skalowalem bledow - teraz skaluje jako pierwiastek z odwrotnosci skali
    double factor_err = TMath::Sqrt(1. / scale_factor);
    for (int i = 1; i <= hist->GetNbinsX(); ++i) { 
        double originalError = hist->GetBinError(i);
        hist->SetBinError(i, originalError * factor_err);
    }
    //hist->Sumw2(0);
}

void draw_ALICE_text(double pt) {
    TLatex ALICE_Text;
    ALICE_Text.SetTextSize(0.04);
    ALICE_Text.SetTextFont(32);
    ALICE_Text.DrawLatexNDC(0.4, 0.83, "#sqrt{s_{NN}}= 5.36 TeV, UPC");
    ALICE_Text.DrawLatexNDC(0.5,0.78, "ALICE cuts");
    ALICE_Text.DrawLatexNDC(0.49, 0.74, "3.4 < #it{#eta}_{#gamma} < 5.3");
    ALICE_Text.DrawLatexNDC(0.47, 0.67, Form("p^{#gamma1}_{T} , p^{#gamma2}_{T} > %.1f GeV", pt));
}

void compare_hists(TH1F *hist1, TH1F *hist2, const char* label1 = "Histogram 1", const char* label2 = "Histogram 2") {
 
    double max1 = hist1->GetMaximum();
    double max2 = hist2->GetMaximum();

    if (max1 > max2) {
        hist1->Draw();
        hist2->Draw("same");
        } 
    else {
        hist2->Draw();
        hist1->Draw("same");
    	}

    auto leg = new TLegend(0.7, 0.75, 0.9, 0.9);
    leg->AddEntry(hist1, label1, "l");
    leg->AddEntry(hist2, label2, "l");
    leg->SetFillColor(10);
    leg->SetBorderSize(2);
    leg->SetTextSize(0.04);
    leg->Draw();
}

void pdf_saving(){

	TFile *file1 = TFile::Open("new_output_alice_yy-yy_09-58_superchic.root");
    TFile *file2 = TFile::Open("MC_samples/new_output_pions_upc.root");
    TFile *file3 = TFile::Open("MC_samples/new_output_electrons_upc.root");
	TFile *file4 = TFile::Open("MC_samples/new_output_photons_upc_As0025.root");
  	TFile *file5 = TFile::Open("MC_samples/new_output_pions_upc_As0025.root");
  	TFile *file6 = TFile::Open("MC_samples/new_output_electrons_upc_As0025.root");
    
    //////////////////////////////////-----DEFAULT-----/////////////////////////////////////
    
    // yy->yy
    TH1F *h_deltaphi1_photons_default = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_deltaphi1");
    TH1F *h_acoplanarity1_photons_default = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_acoplanarity1");
	TH1F *h_ptsum1_photons_default = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_ptsum1");
    TH1F *h_sc_asymmetry1_photons_default = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_sc_asymmetry1");
    TH1F *h_vec_asymmetry1_photons_default = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_vec_asymmetry1");
    TH1F *h_invmass1_photons_default = (TH1F*)file1->Get("/Entries_without_showering/First_Cut/h_invmass1");
    TH1F *h_sc_asymmetry_photons_default = (TH1F*)file1->Get("/Entries_without_showering/Without_Cut/h_sc_asymmetry");
    TH1F *h_sc_asymmetry2_photons_default = (TH1F*)file1->Get("/Entries_without_showering/Second_Cut/h_sc_asymmetry2");
    TH1F *h_invmass_photons_default = (TH1F*)file1->Get("/Entries_without_showering/Without_Cut/h_invmass");
    TH1F *h_invmass2_photons_default = (TH1F*)file1->Get("/Entries_without_showering/Second_Cut/h_invmass2");
    // pi0pi0->yyyy
	TH1F *h_deltaphi1_pions_default = (TH1F*)file2->Get("/Entries_without_showering/First_Cut/h_deltaphi1");
    TH1F *h_acoplanarity1_pions_default = (TH1F*)file2->Get("/Entries_without_showering/First_Cut/h_acoplanarity1");
	TH1F *h_ptsum1_pions_default = (TH1F*)file2->Get("/Entries_without_showering/First_Cut/h_ptsum1");
    TH1F *h_sc_asymmetry1_pions_default = (TH1F*)file2->Get("/Entries_without_showering/First_Cut/h_sc_asymmetry1");
    TH1F *h_vec_asymmetry1_pions_default = (TH1F*)file2->Get("/Entries_without_showering/First_Cut/h_vec_asymmetry1");
    TH1F *h_invmass1_pions_default = (TH1F*)file2->Get("/Entries_without_showering/First_Cut/h_invmass1");
    TH1F *h_sc_asymmetry_pions_default = (TH1F*)file2->Get("/Entries_without_showering/Without_Cut/h_sc_asymmetry");
    TH1F *h_sc_asymmetry2_pions_default = (TH1F*)file2->Get("/Entries_without_showering/Second_Cut/h_sc_asymmetry2");
    TH1F *h_invmass_pions_default = (TH1F*)file2->Get("/Entries_without_showering/Without_Cut/h_invmass");
    TH1F *h_invmass2_pions_default = (TH1F*)file2->Get("/Entries_without_showering/Second_Cut/h_invmass2");
    
    // yy->ee
	TH1F *h_deltaphi1_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/First_Cut/h_deltaphi1");
    TH1F *h_acoplanarity1_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/First_Cut/h_acoplanarity1");
	TH1F *h_ptsum1_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/First_Cut/h_ptsum1");
    TH1F *h_sc_asymmetry1_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/First_Cut/h_sc_asymmetry1");
    TH1F *h_vec_asymmetry1_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/First_Cut/h_vec_asymmetry1");
    TH1F *h_invmass1_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/First_Cut/h_invmass1");
    TH1F *h_sc_asymmetry_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/Without_Cut/h_sc_asymmetry");
    TH1F *h_sc_asymmetry2_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/Second_Cut/h_sc_asymmetry2");
    TH1F *h_invmass_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/Without_Cut/h_invmass");
    TH1F *h_invmass2_electrons_default = (TH1F*)file3->Get("/Entries_without_showering/Second_Cut/h_invmass2");
    
    //////////////////////////////////-----CUT-----/////////////////////////////////////
    
    // yy->yy
    
    TH1F *h_deltaphi1_photons_cut = (TH1F*)file4->Get("/Entries_without_showering/First_Cut/h_deltaphi1");
    TH1F *h_acoplanarity1_photons_cut = (TH1F*)file4->Get("/Entries_without_showering/First_Cut/h_acoplanarity1");
	TH1F *h_ptsum1_photons_cut = (TH1F*)file4->Get("/Entries_without_showering/First_Cut/h_ptsum1");
    TH1F *h_sc_asymmetry1_photons_cut = (TH1F*)file4->Get("/Entries_without_showering/First_Cut/h_sc_asymmetry1");
    TH1F *h_vec_asymmetry1_photons_cut = (TH1F*)file4->Get("/Entries_without_showering/First_Cut/h_vec_asymmetry1");
    TH1F *h_invmass1_photons_cut = (TH1F*)file4->Get("/Entries_without_showering/First_Cut/h_invmass1");
    
    // pi0pi0->yyyy
	TH1F *h_deltaphi1_pions_cut = (TH1F*)file5->Get("/Entries_without_showering/First_Cut/h_deltaphi1");
    TH1F *h_acoplanarity1_pions_cut = (TH1F*)file5->Get("/Entries_without_showering/First_Cut/h_acoplanarity1");
	TH1F *h_ptsum1_pions_cut = (TH1F*)file5->Get("/Entries_without_showering/First_Cut/h_ptsum1");
    TH1F *h_sc_asymmetry1_pions_cut = (TH1F*)file5->Get("/Entries_without_showering/First_Cut/h_sc_asymmetry1");
    TH1F *h_vec_asymmetry1_pions_cut = (TH1F*)file5->Get("/Entries_without_showering/First_Cut/h_vec_asymmetry1");
    TH1F *h_invmass1_pions_cut = (TH1F*)file5->Get("/Entries_without_showering/First_Cut/h_invmass1");
    
    // yy->ee
	TH1F *h_deltaphi1_electrons_cut = (TH1F*)file6->Get("/Entries_without_showering/First_Cut/h_deltaphi1");
    TH1F *h_acoplanarity1_electrons_cut = (TH1F*)file6->Get("/Entries_without_showering/First_Cut/h_acoplanarity1");
	TH1F *h_ptsum1_electrons_cut = (TH1F*)file6->Get("/Entries_without_showering/First_Cut/h_ptsum1");
    TH1F *h_sc_asymmetry1_electrons_cut = (TH1F*)file6->Get("/Entries_without_showering/First_Cut/h_sc_asymmetry1");
    TH1F *h_vec_asymmetry1_electrons_cut = (TH1F*)file6->Get("/Entries_without_showering/First_Cut/h_vec_asymmetry1");
    TH1F *h_invmass1_electrons_cut = (TH1F*)file6->Get("/Entries_without_showering/First_Cut/h_invmass1");
    
    
    //////////////////////////////////////////////////////////////////////////////
    
    // N = sigma * L
    // L_mc = N_mc / sigma_mc
    // scale = L_exp / L_mc = L_exp * sigma_mc / N_mc
    
    // L_exp = 6 nb-1
    double scale_photons = 0.00304956;
	double scale_pions = 1.0/1.25713803/2;
	double scale_electrons = 1.0/0.473037/2;
	
	//poprawki histogramow - correct_hist(#hist_name, #scaling_factor_for_hist, #color_line_for_hist)
	correct_hist(h_deltaphi1_photons_default, scale_photons, kBlue+1);
    correct_hist(h_acoplanarity1_photons_default, scale_photons, kBlue+1);
    correct_hist(h_ptsum1_photons_default, scale_photons, kBlue+1);
    correct_hist(h_sc_asymmetry1_photons_default, scale_photons, kBlue+1);
    correct_hist(h_vec_asymmetry1_photons_default, scale_photons, kBlue+1);
	correct_hist(h_invmass1_photons_default, scale_photons, kBlue+1);
	correct_hist(h_sc_asymmetry_photons_default, scale_photons, kBlue+1);
	correct_hist(h_sc_asymmetry2_photons_default, scale_photons, kBlue+1);
	correct_hist(h_invmass_photons_default, scale_photons, kBlue+1);
	correct_hist(h_invmass2_photons_default, scale_photons, kBlue+1);
	
    correct_hist(h_deltaphi1_pions_default, scale_pions, kGreen+1);
    correct_hist(h_acoplanarity1_pions_default, scale_pions, kGreen+1);
    correct_hist(h_ptsum1_pions_default, scale_pions, kGreen+1);
    correct_hist(h_sc_asymmetry1_pions_default, scale_pions, kGreen+1);
    correct_hist(h_vec_asymmetry1_pions_default, scale_pions, kGreen+1);
	correct_hist(h_invmass1_pions_default, scale_pions, kGreen+1);
	correct_hist(h_sc_asymmetry_pions_default, scale_pions, kGreen+1);
	correct_hist(h_sc_asymmetry2_pions_default, scale_pions, kGreen+1);
	correct_hist(h_invmass_pions_default, scale_pions, kGreen+1);
	correct_hist(h_invmass2_pions_default, scale_pions, kGreen+1);
	
	correct_hist(h_deltaphi1_electrons_default, scale_electrons, kRed+1);
    correct_hist(h_acoplanarity1_electrons_default, scale_electrons, kRed+1);
    correct_hist(h_ptsum1_electrons_default, scale_electrons, kRed+1);
    correct_hist(h_sc_asymmetry1_electrons_default, scale_electrons, kRed+1);
    correct_hist(h_vec_asymmetry1_electrons_default, scale_electrons, kRed+1);
	correct_hist(h_invmass1_electrons_default, scale_electrons, kRed+1);
    correct_hist(h_sc_asymmetry_electrons_default, scale_electrons, kRed+1);
    correct_hist(h_sc_asymmetry2_electrons_default, scale_electrons, kRed+1);
    correct_hist(h_invmass_electrons_default, scale_electrons, kRed+1);
    correct_hist(h_invmass2_electrons_default, scale_electrons, kRed+1);
    
    correct_hist(h_deltaphi1_photons_cut, scale_photons, kBlue+1);
    correct_hist(h_acoplanarity1_photons_cut, scale_photons, kBlue+1);
    correct_hist(h_ptsum1_photons_cut, scale_photons, kBlue+1);
    correct_hist(h_sc_asymmetry1_photons_cut, scale_photons, kBlue+1);
    correct_hist(h_vec_asymmetry1_photons_cut, scale_photons, kBlue+1);
	correct_hist(h_invmass1_photons_cut, scale_photons, kBlue+1);
	
    correct_hist(h_deltaphi1_pions_cut, scale_pions, kGreen+1);
    correct_hist(h_acoplanarity1_pions_cut, scale_pions, kGreen+1);
    correct_hist(h_ptsum1_pions_cut, scale_pions, kGreen+1);
    correct_hist(h_sc_asymmetry1_pions_cut, scale_pions, kGreen+1);
    correct_hist(h_vec_asymmetry1_pions_cut, scale_pions, kGreen+1);
	correct_hist(h_invmass1_pions_cut, scale_pions, kGreen+1);

	correct_hist(h_deltaphi1_electrons_cut, scale_electrons, kRed+1);
    correct_hist(h_acoplanarity1_electrons_cut, scale_electrons, kRed+1);
    correct_hist(h_ptsum1_electrons_cut, scale_electrons, kRed+1);
    correct_hist(h_sc_asymmetry1_electrons_cut, scale_electrons, kRed+1);
    correct_hist(h_vec_asymmetry1_electrons_cut, scale_electrons, kRed+1);
	correct_hist(h_invmass1_electrons_cut, scale_electrons, kRed+1);
	

	string l_sig = "#gamma#gamma#rightarrow#gamma#gamma";
	string l_pi = "#pi^{0}#pi^{0}#rightarrow#gamma#gamma#gamma#gamma";
	string l_el = "#gamma#gamma#rightarrow e^{-} e^{+}";
	
	//saving to pdf file
	TCanvas *c = new TCanvas("c", "hist", 800, 600);
	//c->SetLogy();
	c->SetTickx();
    c->SetTicky();

    string name_of_file = "histograms_upc.pdf"; 

    c->SaveAs((name_of_file + "[").c_str());
	
	//compare_hists(histogram1, histogram2, napis_na_legendzie1, napis_na_legendzie2)
	
	// sc_asymmetries
	
	compare_hists(h_sc_asymmetry_photons_default, h_sc_asymmetry_pions_default, l_sig.c_str(), l_pi.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_sc_asymmetry1_photons_default, h_sc_asymmetry1_pions_default, l_sig.c_str(), l_pi.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_sc_asymmetry2_photons_default, h_sc_asymmetry2_pions_default, l_sig.c_str(), l_pi.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_sc_asymmetry_photons_default, h_sc_asymmetry_electrons_default, l_sig.c_str(), l_el.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_sc_asymmetry1_photons_default, h_sc_asymmetry1_electrons_default, l_sig.c_str(), l_el.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_sc_asymmetry2_photons_default, h_sc_asymmetry2_electrons_default, l_sig.c_str(), l_el.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	//invariant masses
	
	compare_hists(h_invmass_photons_default, h_invmass_pions_default, l_sig.c_str(), l_pi.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_invmass1_photons_default, h_invmass1_pions_default, l_sig.c_str(), l_pi.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_invmass2_photons_default, h_invmass2_pions_default, l_sig.c_str(), l_pi.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_invmass_photons_default, h_invmass_electrons_default, l_sig.c_str(), l_el.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_invmass1_photons_default, h_invmass1_electrons_default, l_sig.c_str(), l_el.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	
	compare_hists(h_invmass2_photons_default, h_invmass2_electrons_default, l_sig.c_str(), l_el.c_str());
	draw_ALICE_text(1.0);
	c->SaveAs(name_of_file.c_str());
	c->Clear();
	

	
	c->SaveAs((name_of_file + "]").c_str());

    delete c;



}

