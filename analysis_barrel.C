void analysis_barrel(){ //main macro

    TFile *file = TFile::Open("/home/kzajac/analysis_lbl/part2/Inputs/output_alice_barrel.root"); // opens root file
    
    TTree *tree = (TTree*)file->Get("Tree");
    
    std::vector <double_t> *px = nullptr;
    std::vector <double_t> *py = nullptr;
    std::vector <double_t> *pz = nullptr;
    std::vector <double_t> *E = nullptr;
    tree->SetBranchAddress("px", &px);
    tree->SetBranchAddress("py", &py);
    tree->SetBranchAddress("pz", &pz);
    tree->SetBranchAddress("E", &E);
    
    std::vector <int> *pdg = nullptr;
    std::vector <int> *mother1 = nullptr;
    std::vector <int> *mother2 = nullptr;
    std::vector <int> *isfinal = nullptr;
    int eventsize;
    tree->SetBranchAddress("pdg", &pdg);
    tree->SetBranchAddress("mother1", &mother1);
    tree->SetBranchAddress("mother2", &mother2);
    tree->SetBranchAddress("isfinal", &isfinal);
    tree->SetBranchAddress("eventsize", &eventsize);


    TLorentzVector p1, p2;
    
    int total_events = tree->GetEntries();


    TH1F *h_pt = new TH1F("h_pt", "Transverse Momentum Distribution; #it{p}_{T} (GeV/c); Events", 30, 0, 15);
    TH1F *h_eta = new TH1F("h_eta", "Pseudorapidity Distribution; #it{#eta}; Events", 100, -1, 6);
    TH1F *h_phi = new TH1F("h_phi", "Azimuthal Angle Distribution; #it{#phi}; Events", 100, -1, 7);
    TH1F *h_rapidity = new TH1F("h_rapidity", "Rapidity Distribution; #it{y}; Events", 100, -1, 6);
    TH1F *h_m = new TH1F("h_m", "Mass of Particle Distribution; m_{#gamma} (GeV/c^{2}); Events", 100, -0.0001, 0.0001);
    TH1F *h_energy = new TH1F("h_energy", "Energy of Particle Distribution; E (GeV); Events", 100, 0, 1000);
    TH1F *h_eventsize = new TH1F("h_eventsize", "Event Size; Size of event; Events", 30, 0, 30);
    TH1F *h_acoplanarity = new TH1F("h_acoplanarity", "Acoplanarity Distribution; 1-|#Delta #phi / #pi|; Events", 100, 0, 0.12);
    TH1F *h_invmass = new TH1F("h_invmass", "Invariant Mass Distribution; M_{#gamma#gamma} (GeV/c^{2}); Events", 100, 0, 50);
    TH1F *h_R = new TH1F("h_R", "Angular Distance - #it{#Delta R} Distribution; #sqrt{(#Delta #eta)^{2}+(#Delta #phi)^{2}}; Events", 100, 2.5, 4.5);
    TH1F *h_deltaphi = new TH1F("h_deltaphi", "#it{#Delta #phi} between two photons Distribution; #Delta #phi; Events", 100, 2.7, 3.2);
    TH1F *h_ptsum = new TH1F("h_ptsum", "Transverse Momentum for system of two photons Distribution; #it{p_{T}} (GeV/c); Events", 100, 0, 0.3);

    TH1F *h_ptmore = new TH1F("h_ptmore", "Transverse Momentum - more energetic photon; #it{p}_{T} (GeV/c); Events", 100, 0, 15);
    TH1F *h_etamore = new TH1F("h_etamore", "Pseudorapidity - more energetic photon; #it{#eta}; Events", 100, -1, 6);
    TH1F *h_phimore = new TH1F("h_phimore", "Azimuthal Angle - more energetic photon; #it{#phi}; Events", 100, -4, 4);
    TH1F *h_ptless = new TH1F("h_ptless", "Transverse Momentum - less energetic photon; #it{p}_{T} (GeV/c); Events", 100, 0, 15);
    TH1F *h_etaless = new TH1F("h_etaless", "Pseudorapidity - less energetic photon; #it{#eta}; Events", 100, -1, 6);
    TH1F *h_philess = new TH1F("h_philess", "Azimuthal Angle - less energetic photon; #it{#phi}; Events", 100, -4, 4);

    TH1F *h_sc_asymmetry = new TH1F("h_sc_asymmetry", "Scalar Asymmetry Distribution; A_{s}; Events", 100, -0.05, 0.25);
    TH1F *h_vec_asymmetry = new TH1F("h_vec_asymmetry", "Vector Asymmetry Distribution; A_{v}; Events", 100, 0, 500);

    TH2F *h_PtvsM = new TH2F("h_PtvsM", "Transverse Momentum vs Invariant Mass; M_{#gamma#gamma}; #it{p_{T}}; Events", 100,1, 6, 100, 0, 0.15);
    TH2F *h_AsvsM = new TH2F("h_AsvsM", "Scalar Asymmetry vs Invariant Mass; M_{#gamma#gamma}; A_{s}; Events", 100,1, 6, 100, 0, 0.1);
    TH2F *h_AvvsM = new TH2F("h_AvvsM", "Vector Asymmetry vs Invariant Mass; M_{#gamma#gamma}; A_{v}; Events", 100,1, 6, 100, 0, 500);
    TH2F *h_AcovsM = new TH2F("h_AcovsM", "Acoplanarity vs Invariant Mass; M_{#gamma#gamma}; 1-|#Delta #phi / #pi|; Events", 100, 1, 6, 100, 0, 0.05);
    
    TH2F *h_PtvsMcut = new TH2F("h_PtvsMcut", "Transverse Momentum vs Invariant Mass - cut; M_{#gamma#gamma}; #it{p_{T}}; Events", 100,4, 5, 100, 0, 0.15);
    TH2F *h_AsvsMcut = new TH2F("h_AsvsMcut", "Scalar Asymmetry vs Invariant Mass - cut; M_{#gamma#gamma}; A_{s}; Events", 100,4, 5, 100, 0, 0.03);
    TH2F *h_AcovsMcut = new TH2F("h_AcovsMcut", "Acoplanarity vs Invariant Mass - cut; M_{#gamma#gamma}; 1-|#Delta #phi / #pi|; Events", 100,4, 5, 100, 0, 0.02);

    TH1F *h_events = new TH1F("h_events", "Number of events / cuts; Cuts; Events", 6, 0, 6);

    // First Cut -> Both photons p_T > 1 GeV
    TH1F *h_pt1 = new TH1F("h_pt1", "Transverse Momentum Distribution; #it{p_{T}} (GeV/c); Events", 100, 0, 15);
    TH1F *h_eta1 = new TH1F("h_eta1", "Pseudorapidity Distribution ; #it{#eta}; Events", 100, -1, 6);
    TH1F *h_phi1 = new TH1F("h_phi1", "Azimuthal Angle Distribution; #it{#phi}; Events", 100, -1, 7);
    TH1F *h_rapidity1 = new TH1F("h_rapidity1", "Rapidity Distribution; #it{y}; Events", 100, -1, 6);
    TH1F *h_m1 = new TH1F("h_m", "Mass of Particle Distribution; m_{#gamma} (GeV/c^{2}); Events", 100, -0.0001, 0.0001);
    TH1F *h_energy1 = new TH1F("h_energy1", "Energy of Particle Distribution; E (GeV); Events", 100, 0, 1000);
    TH1F *h_eventsize1 = new TH1F("h_eventsize1", "Event Size Distribution ; Size of event; Events", 30, 0, 30);
    TH1F *h_acoplanarity1 = new TH1F("h_acoplanarity1", "Acoplanarity Distribution ; 1-|#Delta #phi / #pi|; Events", 100, 0, 0.06);
    TH1F *h_invmass1 = new TH1F("h_invmass1", "Invariant Mass Distribution ; M_{#gamma#gamma} (GeV/c^{2}); Events", 100, 0, 50);
    TH1F *h_R1 = new TH1F("h_R1", "Angular Distance - #Delta R ; #sqrt{(#Delta #eta)^{2}+(#Delta #phi)^{2}}; Events", 100, 2.8, 4.8);
    TH1F *h_deltaphi1 = new TH1F("h_deltaphi1", "#Delta #phi between photons ; #Delta #phi; Events", 100, 2.9, 3.2);
    TH1F *h_ptsum1 = new TH1F("h_ptsum1", "Transverse Momentum for system of two photons ; #it{p_{T}} (GeV/c); Events", 100, 0, 0.3);
    
    TH1F *h_ptmore1 = new TH1F("h_ptmore1", "Transverse Momentum - more energetic photon ; #it{p_{T}} (GeV/c); Events", 100, 0, 15);
    TH1F *h_etamore1 = new TH1F("h_etamore1", "Pseudorapidity - more energetic photon ; #it{#eta}; Events", 100, -1, 6);
    TH1F *h_phimore1 = new TH1F("h_phimore1", "Azimuthal Angle - more energetic photon ; #it{#phi}; Events", 100, -4, 4);
    TH1F *h_ptless1 = new TH1F("h_ptless1", "Transverse Momentum - less energetic photon ; #it{#p_{T}} (GeV/c); Events", 100, 0, 15);
    TH1F *h_etaless1 = new TH1F("h_etaless1", "Pseudorapidity - less energetic photon ; #it{#eta}; Events", 100, -1, 6);
    TH1F *h_philess1 = new TH1F("h_philess1", "Azimuthal Angle - less energetic photon ; #it{#phi}; Events", 100, -4, 4);
    TH1F *h_sc_asymmetry1 = new TH1F("h_sc_asymmetry1", "Scalar Asymmetry Distribution ; A_{s}; Events", 100, 0, 0.15);
    TH1F *h_vec_asymmetry1 = new TH1F("h_vec_asymmetry1", "Vector Asymmetry Distribution ; A_{v}; Events", 100, 0, 500);

    // Second Cut -> Both photons p_T > 2 GeV
    TH1F *h_pt2 = new TH1F("h_pt2", "Transverse Momentum ; #it{p_{T}} (GeV/c); Events", 50, 0, 15);
    TH1F *h_eta2 = new TH1F("h_eta2", "Pseudorapidity ; it{#eta}; Events", 50, -1, 6);
    TH1F *h_phi2 = new TH1F("h_phi2", "Azimuthal Angle ; it{#phi}; Events", 50, -1, 7);
    TH1F *h_rapidity2 = new TH1F("h_rapidity2", "Rapidity Distribution; #it{y}; Events", 50, -1, 6);
    TH1F *h_m2 = new TH1F("h_m", "Mass of Particle Distribution; m_{#gamma} (GeV/c^{2}); Events", 50, -0.0001, 0.0001);
    TH1F *h_energy2 = new TH1F("h_energy2", "Energy of Particle Distribution; E (GeV); Events ", 50, 0, 1000);
    TH1F *h_eventsize2 = new TH1F("h_eventsize2", "Event Size ; Size of event; Events", 30, 0, 30);
    TH1F *h_acoplanarity2 = new TH1F("h_acoplanarity2", "Acoplanarity ; 1-|#Delta #phi / #pi|; Events", 50, -0.005, 0.035);
    TH1F *h_invmass2 = new TH1F("h_invmass2", "Invariant Mass ; M_{#gamma#gamma} (GeV/c^{2}); Events", 50, 0, 50);
    TH1F *h_R2 = new TH1F("h_R2", "Angular Distance - #Delta R ; #sqrt{(#Delta #eta)^{2}+(#Delta #phi)^{2}}; Events ", 50, 2.9, 4.5);
    TH1F *h_deltaphi2 = new TH1F("h_deltaphi2", "#Delta #phi ; #Delta #phi; Events", 50, 3.06, 3.16);
    TH1F *h_ptsum2 = new TH1F("h_ptsum2", "Transverse Momentum for system of two photons ; #it{p_{T}} (GeV/c); Events", 50, 0, 0.3);
    
    TH1F *h_ptmore2 = new TH1F("h_ptmore2", "Transverse Momentum - more energetic photon ; #it{p_{T}} (GeV/c); Events", 50, 0, 15);
    TH1F *h_etamore2 = new TH1F("h_etamore2", "Pseudorapidity - more energetic photon ; #it{#eta}; Events", 50, -1, 6);
    TH1F *h_phimore2 = new TH1F("h_phimore2", "Azimuthal Angle - more energetic photon ; #it{#phi}; Events", 50, -4, 4);
    TH1F *h_ptless2 = new TH1F("h_ptless2", "Transverse Momentum - less energetic photon ; #it{#p_{T}} (GeV/c); Events", 50, 0, 15);
    TH1F *h_etaless2 = new TH1F("h_etaless2", "Pseudorapidity - less energetic photon ; #it{#eta}; Events", 50, -1, 6);
    TH1F *h_philess2 = new TH1F("h_philess2", "Azimuthal Angle - less energetic photon ; #it{#phi}; Events", 50, -4, 4);
    TH1F *h_sc_asymmetry2 = new TH1F("h_sc_asymmetry2", "Scalar Asymmetry ; A_{s}; Events", 50, 0, 0.1);
    TH1F *h_vec_asymmetry2 = new TH1F("h_vec_asymmetry2", "Vector Asymmetry ; A_{v}; Events", 50, 0, 500);
    

	TH1F *h_phi_first = new TH1F("h_phi_first", "Azimuthal Angle Distribution; #it{#phi}; Events", 100, -1, 7);
	TH1F *h_phi_second = new TH1F("h_phi_second", "Azimuthal Angle Distribution; #it{#phi}; Events", 100, -1, 7);
    
    //////// ======== MAIN LOOP ======== /////////

    std::cout << "Generation over loop ..." << std::endl;
	
	std::vector<float> central_region;
    std::vector<float> forward_region;
            
    for (int i=0; i<total_events; i++){

        tree->GetEntry(i);
        
        std::vector<int> photons_indexes;
        
        h_events->Fill(0); // All entries in bin 0
        
        if (eventsize != 7) {continue;} // Rejecting showering events

        cout << "Event: " << i << endl;
        h_events->Fill(1); // All entries without those that have != 10 number of particles in bin 1
        
        for (int j = 0; j < px->size(); j++){

//        cout << "Particle: " << j << " Id: " << (*pdg)[j] << " Mothers: " << (*mother1)[j] << ", " << (*mother2)[j] << " Energy: " << (*E)[j]<< endl;

            if ((*pdg)[j] == 22 && (*isfinal)[j] == 1){

                photons_indexes.push_back(j);
                h_eventsize->Fill(eventsize);

                }
            }

        
        if (photons_indexes.size() == 2){
            
            h_events->Fill(2);
            
            int index_1 = photons_indexes.at(0);
            int index_2 = photons_indexes.at(1);
            p1.SetPxPyPzE(px->at(index_1), py->at(index_1), pz->at(index_1), E->at(index_1));
            p2.SetPxPyPzE(px->at(index_2), py->at(index_2), pz->at(index_2), E->at(index_2));
            
            double_t pt1 = p1.Pt();
            double_t pt2 = p2.Pt();
            
			double_t eta1 = p1.Eta();
            double_t eta2 = p2.Eta();
             
            double_t rapidity1 = p1.Rapidity();
			double_t rapidity2 = p2.Rapidity();
			
			double_t phi1 = p1.Phi() + TMath::Pi();
            double_t phi2 = p2.Phi() + TMath::Pi();
            
            double_t delta_phi = TMath::Abs(phi1 - phi2);
            if (delta_phi > TMath::Pi()){delta_phi = 2 * TMath::Pi() - delta_phi;}
            double_t acoplanarity = 1 - delta_phi / TMath::Pi();
            
            double_t invmass = (p1 + p2).M();
            
            double_t delta_eta = TMath::Abs(eta1 - eta2);
            double_t R = TMath::Sqrt(delta_eta * delta_eta + delta_phi * delta_phi);
            
            TVector2 pt_sum(px->at(index_1) + px->at(index_2), py->at(index_1) + py->at(index_2));
            double_t pt_2y = pt_sum.Mod();
            
            double_t scalar_asymmetry = TMath::Abs((TMath::Abs(pt1) - TMath::Abs(pt2)) / (TMath::Abs(pt1) + TMath::Abs(pt2)));
            double_t vector_asymmetry = TMath::Abs(TMath::Abs(pt1 + pt2)) / (TMath::Abs(pt1 - pt2));
            
            double_t e1 = p1.E();
            double_t e2 = p2.E();
            
            double_t radian = 57.295779;
             
            // PCM
            // if (
            // rand() / (float)RAND_MAX >= 0.95 
            // and 	
            // 	((eta1 > -0.9 && eta1 < 0.9) and (pt1 > 0.7)
            // and
           	// 	(eta2 > -0.9 && eta2 < 0.9) and (pt2 > 0.7))
            // )
            // {
            
            // EMCAL
            // if (
            // 	(
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	)
            // 	and (pt1 > 0.5) 
            // and
            // 	(
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	)
            // 	and (pt2 > 0.5)
            // ){ 
            
            
            //PHOS
            // if (
            // 	(
            // 	(eta1 > -0.13 && eta1 < 0.13) 
            // 	and 
            // 	(phi1 > 190/radian && phi1 < 320/radian)
            // 	) 
            // and	
            // 	(
            // 	(eta2 > -0.13 && eta2 < 0.13) 
            // 	and 
            // 	(phi2 > 190/radian && phi2 < 320/radian)
            // 	) 
           	// ) {
            
            

            // PCM + EMCAL
            // if (
            // (	
            // 	((eta1 > -0.9 && eta1 < 0.9 && rand() / (float)RAND_MAX >= 0.95) and (pt1 > 0.7))
            // and
            // 	((
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	) and (pt2 > 0.5))
            // )
            // or
            // (
            // 	((eta2 > -0.9 && eta2 < 0.9 && rand() / (float)RAND_MAX >= 0.95) and (pt2 > 0.7))
            // and
            // 	((
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	) and (pt1 > 0.5))
            // )
            
            // )
            // {
            
            
            // PCM + PHOS
            // if (
            // (	
            // 	((eta1 > -0.9 && eta1 < 0.9 && rand() / (float)RAND_MAX >= 0.95) and (pt1 > 0.7))
            // and
           	// 	(
            // 	(eta2 > -0.13 && eta2 < 0.13) 
            // 	and 
            // 	(phi2 > 190/radian && phi2 < 320/radian)
            // 	)
            // )
            // or
            // (	
            // 	((eta2 > -0.9 && eta2 < 0.9 && rand() / (float)RAND_MAX >= 0.95) and (pt2 > 0.7))
            // and
           	// 	(
            // 	(eta1 > -0.13 && eta1 < 0.13) 
            // 	and 
            // 	(phi1 > 190/radian && phi1 < 320/radian)
            // 	)
            // )
            // ){
            
            
            // EMCAL + PHOS
            // if (
            // (	
            // 	((
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	) and (pt2 > 0.5))
            // and
           	// 	(
            // 	(eta1 > -0.13 && eta1 < 0.13) 
            // 	and 
            // 	(phi1 > 190/radian && phi1 < 320/radian)
            // 	)
            // )
            // or	
            // (	
            // 	((
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	) and (pt1 > 0.5))
            // and
           	// 	(
            // 	(eta2 > -0.13 && eta2 < 0.13) 
            // 	and 
            // 	(phi2 > 190/radian && phi2 < 320/radian)
            // 	)
            // )
            // ){
            
            
            // EMCAL trig + EMCAL
            // if (
           	// ((
            // 	(
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	)
            // 	and (pt1 > 2.5) )
            // and
            // 	((
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	)
            // 	and (pt2 > 0.5))
            // )
            // or
            // (
            // 	((
            // 	(eta2 > -0.68 && eta2 < 0.68) and (187/radian > phi2 && phi2 > 80/radian) or
            // 	(eta2 > 0.22 && eta2 < 0.68) and (320/radian > phi2 && phi2 > 260/radian) or
            // 	(eta2 > -0.68 && eta2 < 0.68) and (327/radian > phi2 && phi2 > 320/radian)
            // 	)
            // 	and (pt2 > 2.5) )
            // and
            // 	((
            // 	(eta1 > -0.68 && eta1 < 0.68) and (187/radian > phi1 && phi1 > 80/radian) or
            // 	(eta1 > 0.22 && eta1 < 0.68) and (320/radian > phi1 && phi1 > 260/radian) or
            // 	(eta1 > -0.68 && eta1 < 0.68) and (327/radian > phi1 && phi1 > 320/radian)
            // 	)
            // 	and (pt1 > 0.5))
            // )
            // ){ 
            
            
            h_events->Fill(3); 
			
            //if (scalar_asymmetry < 0.025){
        
        
            h_pt->Fill(pt1);
            h_pt->Fill(pt2);
            
            h_eta->Fill(eta1);
            h_eta->Fill(eta2);
            
            h_rapidity->Fill(rapidity1);
            h_rapidity->Fill(rapidity2);

            
            h_phi->Fill(phi1);
            h_phi->Fill(phi2);

            
            h_deltaphi->Fill(delta_phi);
            
           
            h_acoplanarity->Fill(acoplanarity);


            h_invmass->Fill(invmass);
            
            
            h_R->Fill(R);

            
            h_ptsum->Fill(pt_2y);
            

            if (p1.E() > p2.E()){
           
            h_ptmore->Fill(pt1);
            h_etamore->Fill(eta1);
            h_phimore->Fill(phi1);
            h_ptless->Fill(pt2);
            h_etaless->Fill(eta2);
            h_philess->Fill(phi2);

            }
            else if(p2.E() > p1.E()){
            
            h_ptmore->Fill(pt2);
            h_etamore->Fill(eta2);
            h_phimore->Fill(phi2);
            h_ptless->Fill(pt1);
            h_etaless->Fill(eta1);
            h_philess->Fill(phi1);
            }
            
            
            h_sc_asymmetry->Fill(scalar_asymmetry);
            h_vec_asymmetry->Fill(vector_asymmetry);
            
            
            h_energy->Fill(e1);
            h_energy->Fill(e2);

            h_PtvsM->Fill(invmass, pt_2y);
            h_AsvsM->Fill(invmass, scalar_asymmetry);
            h_AvvsM->Fill(invmass, vector_asymmetry);
            h_AcovsM->Fill(invmass, acoplanarity);

            h_PtvsMcut->Fill(invmass, pt_2y);
            h_AsvsMcut->Fill(invmass, scalar_asymmetry);
            h_AcovsMcut->Fill(invmass, acoplanarity);
			
    // Both photons p_T > 1 GeV
    if (p1.Pt() > 1 and p2.Pt() > 1){
            
            h_events->Fill(4);
            
            h_pt1->Fill(pt1);
            h_pt1->Fill(pt2);
            h_eta1->Fill(eta1);
            h_eta1->Fill(eta2);
            h_phi1->Fill(phi1);
            h_phi1->Fill(phi2);
            h_rapidity1->Fill(rapidity1);
            h_rapidity1->Fill(rapidity2);
            h_eventsize1->Fill(eventsize);
            h_acoplanarity1->Fill(acoplanarity);
            h_energy1->Fill(e1);
            h_energy1->Fill(e2);
            h_invmass1->Fill(invmass);
            h_R1->Fill(R);
            h_deltaphi1->Fill(delta_phi);
            h_ptsum1->Fill(pt_sum.Mod());
            
            if (p1.E() > p2.E()){
           
            h_ptmore1->Fill(pt1);
            h_etamore1->Fill(eta1);
            h_phimore1->Fill(phi1);
            h_ptless1->Fill(pt2);
            h_etaless1->Fill(eta2);
            h_philess1->Fill(phi2);

            }
            else if(p2.E() > p1.E()){
            
            h_ptmore1->Fill(pt2);
            h_etamore1->Fill(eta2);
            h_phimore1->Fill(phi2);
            h_ptless1->Fill(pt1);
            h_etaless1->Fill(eta1);
            h_philess1->Fill(phi1);
            }
            h_sc_asymmetry1->Fill(scalar_asymmetry);
            h_vec_asymmetry1->Fill(vector_asymmetry);    
    }

    // Both photons p_T > 2 GeV
    if (p1.Pt() > 2 and p2.Pt() >2){
            
            h_events->Fill(5);
            
            h_pt2->Fill(pt1);
            h_pt2->Fill(pt2);
            h_eta2->Fill(eta1);
            h_eta2->Fill(eta2);
            h_phi2->Fill(phi1);
            h_phi2->Fill(phi2);
            h_rapidity2->Fill(rapidity1);
            h_rapidity2->Fill(rapidity2);
            h_eventsize2->Fill(eventsize);
            h_acoplanarity2->Fill(acoplanarity);
            h_energy2->Fill(e1);
            h_energy2->Fill(e2);
            h_invmass2->Fill(invmass);
            h_R2->Fill(R);
            h_deltaphi2->Fill(delta_phi);
            h_ptsum2->Fill(pt_sum.Mod());
            
            if (p1.E() > p2.E()){
           
            h_ptmore2->Fill(pt1);
            h_etamore2->Fill(eta1);
            h_phimore2->Fill(phi1);
            h_ptless2->Fill(pt2);
            h_etaless2->Fill(eta2);
            h_philess2->Fill(phi2);

            }
            else if(p2.E() > p1.E()){
            
            h_ptmore2->Fill(pt2);
            h_etamore2->Fill(eta2);
            h_phimore2->Fill(phi2);
            h_ptless2->Fill(pt1);
            h_etaless2->Fill(eta1);
            h_philess2->Fill(phi1);
            }
            h_sc_asymmetry2->Fill(scalar_asymmetry);
            h_vec_asymmetry2->Fill(vector_asymmetry);    
        }

            
        //} //cut ending  
        //}
        photons_indexes.clear();
    }
}
    


    std::cout << "Saving histograms ..." << std::endl;


    //////// ======== HISTOGRAMS SAVING TO NEW .ROOT FILE ======== /////////

    TFile *newfile = new TFile("new_output_alice_barrel_ALLSURV.root", "RECREATE");

    newfile->cd();

    // saving entries without showering (no. of particles in event == 10)
    TDirectory *maindir = newfile->mkdir("Entries_without_showering");
    maindir->cd();
    
    h_events->Write();
    
    TDirectory *dir1 = maindir->mkdir("Without_Cut"); // all entries
    dir1->cd();

    h_pt->Write();
    h_eta->Write();
    h_phi->Write();
    h_rapidity->Write();
    h_m->Write();
    h_energy->Write();
    h_eventsize->Write();
    h_acoplanarity->Write();
    h_invmass->Write();
    h_R->Write();
    h_deltaphi->Write();
    h_ptsum->Write();
    
    h_ptmore->Write();
    h_etamore->Write();
    h_phimore->Write();
    h_ptless->Write();
    h_etaless->Write();
    h_philess->Write();

    h_sc_asymmetry->Write();
    h_vec_asymmetry->Write();

    h_PtvsM->Write();
    h_AsvsM->Write();
    h_AvvsM->Write();
    h_AcovsM->Write();
    h_PtvsMcut->Write();
    h_AsvsMcut->Write();
    h_AcovsMcut->Write();
    
    h_phi_first->Write();
    h_phi_second->Write();
	
    newfile->cd();
    maindir->cd();
    
    TDirectory *dir2 = maindir->mkdir("First_Cut"); // p_T > 1 GeV
    dir2->cd();
    
    h_pt1->Write();
    h_eta1->Write();
    h_phi1->Write();
    h_rapidity1->Write();
    h_m1->Write();
    h_energy1->Write();
    h_eventsize1->Write();
    h_acoplanarity1->Write();
    h_invmass1->Write();
    h_R1->Write();
    h_deltaphi1->Write();
    h_ptsum1->Write();
    
    h_ptmore1->Write();
    h_etamore1->Write();
    h_phimore1->Write();
    h_ptless1->Write();
    h_etaless1->Write();
    h_philess1->Write();

    h_sc_asymmetry1->Write();
    h_vec_asymmetry1->Write();

    newfile->cd();
    maindir->cd();
    
    TDirectory *dir3 = maindir->mkdir("Second_Cut"); // p_T > 2 GeV
    dir3->cd();

    h_pt2->Write();
    h_eta2->Write();
    h_phi2->Write();
    h_rapidity2->Write();
    h_m2->Write();
    h_energy2->Write();
    h_eventsize2->Write();
    h_acoplanarity2->Write();
    h_invmass2->Write();
    h_R2->Write();
    h_deltaphi2->Write();
    h_ptsum2->Write();
    
    h_ptmore2->Write();
    h_etamore2->Write();
    h_phimore2->Write();
    h_ptless2->Write();
    h_etaless2->Write();
    h_philess2->Write();

    h_sc_asymmetry2->Write();
    h_vec_asymmetry2->Write();


    newfile->Close(); 

    cout << "Done." << endl;

}
