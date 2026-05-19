package com.example.nativeguardapp;

import androidx.appcompat.app.AppCompatActivity;

import android.graphics.Color;
import android.os.Bundle;

import com.example.nativeguardapp.databinding.ActivityMainBinding;

public class MainActivity extends AppCompatActivity {

    static {
        System.loadLibrary("native-lib");
    }

    private ActivityMainBinding binding;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        binding = ActivityMainBinding.inflate(getLayoutInflater());
        setContentView(binding.getRoot());

        updateSecurityDisplay();
    }

    private void updateSecurityDisplay() {
        boolean suspicious = isEnvironmentSuspicious();

        if (suspicious) {
            binding.securityStatusText.setText(R.string.security_status_warning);
            binding.securityStatusText.setTextColor(Color.rgb(183, 28, 28));
            binding.nativeGreetingText.setText(R.string.native_output_blocked);
            binding.factorialResultText.setText(R.string.factorial_output_blocked);
            return;
        }

        int sampleValue = 5;
        binding.securityStatusText.setText(R.string.security_status_ok);
        binding.securityStatusText.setTextColor(Color.rgb(27, 94, 32));
        binding.nativeGreetingText.setText(getNativeGreeting());
        binding.factorialResultText.setText(
                getString(R.string.factorial_result_format, sampleValue, computeFactorial(sampleValue)));
    }

    public native boolean isEnvironmentSuspicious();

    public native String getNativeGreeting();

    public native int computeFactorial(int n);
}
